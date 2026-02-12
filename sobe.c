#include <furi_hal_infrared.h>
#include "analysis.h"
#include "ir_worker.h"
#include "sobe_app_i.h"
#include "ui.h"

static SobeApp* sobe_app_alloc() {
    SobeApp* app = malloc(sizeof(SobeApp));
    app->gui = furi_record_open(RECORD_GUI);
    app->notifications = furi_record_open(RECORD_NOTIFICATION);
    app->data_mutex = furi_mutex_alloc(FuriMutexTypeNormal);

    app->mode = SobeModePassive;
    app->hw_config = SobeHwInternalLoop;
    app->is_running = true;
    app->show_splash = true;
    app->show_hw_select = false;
    app->splash_start_tick = furi_get_tick();
    app->ext_module = false;
    app->last_detection_tick = 0;
    app->last_notification_probability = 0;

    memset(&app->data, 0, sizeof(SobeData));

    return app;
}

static void sobe_app_free(SobeApp* app) {
    notification_message(app->notifications, &sequence_blink_stop);
    notification_message(app->notifications, &sequence_reset_rgb);
    furi_mutex_free(app->data_mutex);
    furi_record_close(RECORD_GUI);
    furi_record_close(RECORD_NOTIFICATION);
    free(app);
}

int32_t sobe_app(void* p) {
    UNUSED(p);
    SobeApp* app = sobe_app_alloc();

    FuriMessageQueue* event_queue = furi_message_queue_alloc(8, sizeof(SobeEvent));

    ViewPort* view_port = view_port_alloc();
    view_port_draw_callback_set(view_port, sobe_ui_render_callback, app);
    view_port_input_callback_set(view_port, sobe_ui_input_callback, event_queue);
    gui_add_view_port(app->gui, view_port, GuiLayerFullscreen);

    SobeWorker* worker = sobe_worker_alloc();
    worker->app = app;
    SobeAnalysis* analysis = sobe_analysis_alloc(app, worker);

    sobe_worker_start(worker);
    sobe_analysis_start(analysis);

    SobeEvent event;
    while(app->is_running) {
        if(app->show_splash && (furi_get_tick() - app->splash_start_tick > 2000)) {
            app->show_splash = false;
        }

        if(furi_message_queue_get(event_queue, &event, 50) == FuriStatusOk) {
            if(event.type == SobeEventTypeInput) {
                if(event.input.type == InputTypeShort) {
                    if(event.input.key == InputKeyBack) {
                        if(app->show_hw_select) {
                            app->show_hw_select = false;
                        } else if(app->mode == SobeModeActive) {
                            app->mode = SobeModePassive;
                            sobe_worker_change_mode(worker, false);
                        } else {
                            app->is_running = false;
                        }
                    } else if(event.input.key == InputKeyOk) {
                        if(app->show_splash) {
                            app->show_splash = false;
                        } else if(app->mode == SobeModePassive) {
                            app->show_hw_select = true;
                        } else {
                            // In active mode, OK stops it? Or does nothing.
                            // Let Back button handle stopping.
                        }
                    } else if(app->show_hw_select) {
                        if(event.input.key == InputKeyUp) {
                            app->hw_config = SobeHwExternalTX;
                            app->mode = SobeModeActive;
                            app->show_hw_select = false;
                            // Need to pass config to worker? OR handle in worker based on App state?
                            // Better to update worker logic to read app state or handle generic Active event.
                            // For simplicity, we assume worker reads app state or we rely on generic "Active" event
                            // and worker checks config from a shared place or we update worker struct.
                            // BUT worker runs in separate thread. We should pass config or have worker read it safely.
                            // Let's rely on the fact that we can't easily pass payload in event.
                            // We will add a function to set config in worker.
                            sobe_worker_change_mode(worker, true);
                        } else if(event.input.key == InputKeyDown) {
                            app->hw_config = SobeHwExternalRX;
                            app->mode = SobeModeActive;
                            app->show_hw_select = false;
                            sobe_worker_change_mode(worker, true);
                        } else if(event.input.key == InputKeyLeft) {
                            app->hw_config = SobeHwInternalLoop;
                            app->mode = SobeModeActive;
                            app->show_hw_select = false;
                            sobe_worker_change_mode(worker, true);
                        }
                    }
                }
            }
        }
        if(furi_get_tick() - app->last_detection_tick > 1000) {
            bool ext = (furi_hal_infrared_detect_tx_output() != FuriHalInfraredTxPinInternal);
            app->last_detection_tick = furi_get_tick();
            if(ext != app->ext_module) {
                app->ext_module = ext;
                if(ext) {
                    FURI_LOG_I("Sobe", "External IR module detected");
                    furi_hal_infrared_set_tx_output(FuriHalInfraredTxPinExtPA7);
                } else {
                    FURI_LOG_I("Sobe", "Internal IR module active");
                    furi_hal_infrared_set_tx_output(FuriHalInfraredTxPinInternal);
                }
            }
        }

        view_port_update(view_port);
    }

    sobe_analysis_stop(analysis);
    sobe_worker_stop(worker);

    sobe_analysis_free(analysis);
    sobe_worker_free(worker);

    gui_remove_view_port(app->gui, view_port);
    view_port_free(view_port);
    furi_message_queue_free(event_queue);

    sobe_app_free(app);
    return 0;
}
