#include "analysis.h"

#define AMBIENT_WINDOW        100
#define PROBABILITY_THRESHOLD 70

static int32_t sobe_analysis_thread(void* context) {
    SobeAnalysis* analysis = context;
    IrPulse pulse;
    uint32_t pulse_count = 0;
    uint32_t modulation_matches = 0;

    while(analysis->app->is_running) {
        size_t read = furi_stream_buffer_receive(
            analysis->worker->pulse_stream, &pulse, sizeof(IrPulse), 100);

        if(read == sizeof(IrPulse)) {
            pulse_count++;

            if(pulse.duration > 10 && pulse.duration < 40) {
                modulation_matches++;
            }
        }

        if(pulse_count >= AMBIENT_WINDOW) {
            furi_mutex_acquire(analysis->app->data_mutex, FuriWaitForever);

            analysis->app->data.ambient_level = (pulse_count > 300) ? 100 : (pulse_count / 3);

            uint8_t mod_score = (modulation_matches * 100) / pulse_count;

            if(analysis->app->mode == SobeModeActive) {
                analysis->app->data.reflection_level = mod_score;
                analysis->app->data.probability =
                    (mod_score > PROBABILITY_THRESHOLD) ? mod_score : (mod_score / 2);
            } else {
                analysis->app->data.reflection_level = 0;
                analysis->app->data.probability = mod_score;
            }

            uint8_t current_tier = 0;
            if(analysis->app->data.probability > 80) {
                current_tier = 2;
            } else if(analysis->app->data.probability > 50) {
                current_tier = 1;
            }

            if(current_tier != analysis->app->last_notification_probability) {
                analysis->app->last_notification_probability = current_tier;
                if(current_tier == 2) {
                    notification_message(analysis->app->notifications, &sequence_blink_start_red);
                    notification_message(analysis->app->notifications, &sequence_single_vibro);
                } else if(current_tier == 1) {
                    notification_message(
                        analysis->app->notifications, &sequence_blink_start_yellow);
                } else {
                    notification_message(analysis->app->notifications, &sequence_blink_stop);
                }
            }

            pulse_count = 0;
            modulation_matches = 0;

            furi_mutex_release(analysis->app->data_mutex);
        }
    }

    return 0;
}

SobeAnalysis* sobe_analysis_alloc(SobeApp* app, SobeWorker* worker) {
    SobeAnalysis* analysis = malloc(sizeof(SobeAnalysis));
    analysis->app = app;
    analysis->worker = worker;
    analysis->thread = furi_thread_alloc_ex("SobeAnalysis", 1024, sobe_analysis_thread, analysis);
    return analysis;
}

void sobe_analysis_free(SobeAnalysis* analysis) {
    furi_thread_free(analysis->thread);
    free(analysis);
}

void sobe_analysis_start(SobeAnalysis* analysis) {
    furi_thread_start(analysis->thread);
}

void sobe_analysis_stop(SobeAnalysis* analysis) {
    furi_thread_join(analysis->thread);
}
