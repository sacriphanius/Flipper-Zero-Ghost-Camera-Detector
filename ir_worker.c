#include "ir_worker.h"
#include "sobe_app_i.h"
#include <furi_hal_infrared.h>

#define IR_PULSE_BUFFER_SIZE (1024 * sizeof(IrPulse))

static void ir_receive_callback(void* context, bool level, uint32_t duration) {
    SobeWorker* worker = context;
    if(!worker->is_active) return;

    IrPulse pulse = {.level = level, .duration = duration};
    furi_stream_buffer_send(worker->pulse_stream, &pulse, sizeof(IrPulse), 0);
}

static FuriHalInfraredTxGetDataState
    sobe_worker_tx_callback(void* context, uint32_t* duration, bool* level) {
    UNUSED(context);
    *duration = 10000;
    *level = true;
    return FuriHalInfraredTxGetDataStateLastDone;
}

static int32_t sobe_worker_thread(void* context) {
    SobeWorker* worker = context;
    SobeWorkerEvent event;
    bool active_sweep = false;

    furi_hal_infrared_async_rx_set_capture_isr_callback(ir_receive_callback, worker);
    furi_hal_infrared_async_rx_start();

    while(1) {
        // Dynamic timeout: If active scanning, don't wait (0). If passive, sleep (200).
        uint32_t timeout_ticks = active_sweep ? 0 : 200;

        if(furi_message_queue_get(worker->event_queue, &event, timeout_ticks) == FuriStatusOk) {
            if(event == SobeWorkerEventStop) break;
            if(event == SobeWorkerEventModeActive) active_sweep = true;
            if(event == SobeWorkerEventModePassive) active_sweep = false;
        }

        if(active_sweep && worker->app) {
            SobeApp* app = (SobeApp*)worker->app;
            SobeHwConfig hw_config = app->hw_config;

            if(hw_config == SobeHwInternalLoop) {
                // Internal Loop: Safe mode (RX Stop -> TX -> RX Start)
                furi_hal_infrared_async_rx_stop();
                furi_hal_infrared_async_tx_set_data_isr_callback(sobe_worker_tx_callback, NULL);
                furi_hal_infrared_async_tx_start(38000, 0.5f);
                furi_delay_ms(12);
                furi_hal_infrared_async_tx_stop();
                furi_hal_infrared_async_rx_start();
                furi_delay_ms(15);

            } else if(hw_config == SobeHwExternalTX) {
                // External TX: User provides light. We just listen continuously.
                // RX is already running. Just delay to avoid busy loop.
                furi_delay_ms(10);

            } else if(hw_config == SobeHwExternalRX) {
                // External RX: We transmit continuously. RX stays on (external sensor).
                furi_hal_infrared_async_tx_set_data_isr_callback(sobe_worker_tx_callback, NULL);
                furi_hal_infrared_async_tx_start(38000, 0.5f);
                furi_delay_ms(12);
                furi_hal_infrared_async_tx_stop();
                furi_delay_ms(15);
            }
        }
    }

    furi_hal_infrared_async_rx_stop();
    furi_hal_infrared_async_rx_set_capture_isr_callback(NULL, NULL);
    return 0;
}

SobeWorker* sobe_worker_alloc() {
    SobeWorker* worker = malloc(sizeof(SobeWorker));
    worker->event_queue = furi_message_queue_alloc(8, sizeof(SobeWorkerEvent));
    worker->pulse_stream = furi_stream_buffer_alloc(IR_PULSE_BUFFER_SIZE, 1);
    worker->is_active = false;
    worker->app = NULL;
    worker->thread = furi_thread_alloc_ex("SobeWorker", 1024, sobe_worker_thread, worker);
    return worker;
}

void sobe_worker_free(SobeWorker* worker) {
    furi_thread_free(worker->thread);
    furi_message_queue_free(worker->event_queue);
    furi_stream_buffer_free(worker->pulse_stream);
    free(worker);
}

void sobe_worker_start(SobeWorker* worker) {
    worker->is_active = true;
    furi_thread_start(worker->thread);
}

void sobe_worker_stop(SobeWorker* worker) {
    SobeWorkerEvent event = SobeWorkerEventStop;
    furi_message_queue_put(worker->event_queue, &event, FuriWaitForever);
    furi_thread_join(worker->thread);
    worker->is_active = false;
}

void sobe_worker_change_mode(SobeWorker* worker, bool active_mode) {
    SobeWorkerEvent event = active_mode ? SobeWorkerEventModeActive : SobeWorkerEventModePassive;
    furi_message_queue_put(worker->event_queue, &event, FuriWaitForever);
}
