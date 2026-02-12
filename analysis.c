#include "analysis.h"

#define AMBIENT_WINDOW        100
#define PROBABILITY_THRESHOLD 70

static int32_t sobe_analysis_thread(void* context) {
    SobeAnalysis* analysis = context;
    IrPulse pulse;
    uint32_t pulse_count = 0;
    uint32_t modulation_matches = 0;
    uint32_t last_update_tick = furi_get_tick();

    while(analysis->app->is_running) {
        size_t read = furi_stream_buffer_receive(
            analysis->worker->pulse_stream, &pulse, sizeof(IrPulse), 100);

        if(read == sizeof(IrPulse)) {
            pulse_count++;

            if(analysis->app->mode == SobeModeActive) {
                // Active Mode: Ignore short noise (< 200us).
                // We transmit 10ms (10000us), so reflections should be long.
                if(pulse.duration > 200) {
                    modulation_matches++;
                }
            } else {
                // Passive Mode: Look for specific short camera pulses (10-40us)
                if(pulse.duration > 10 && pulse.duration < 40) {
                    modulation_matches++;
                }
            }
        }

        // Check for time-based update window (100ms)
        if(furi_get_tick() - last_update_tick > 100) {
            furi_mutex_acquire(analysis->app->data_mutex, FuriWaitForever);

            // Ambient Level: 100ms window
            // If we get >40 noise pulses, that's high ambient (captures saturation faster)
            uint32_t ambient_calc = pulse_count * 3;
            analysis->app->data.ambient_level = (ambient_calc > 100) ? 100 : ambient_calc;

            if(analysis->app->mode == SobeModeActive) {
                // Active Mode: Reflection Level
                // Window is 2.5x shorter (100ms vs 250ms). We expect ~2-3 pulses per window.
                // 1 match = 25%, 4 matches = 100%
                uint32_t signal_calc = (modulation_matches * 25);
                if(signal_calc > 100) signal_calc = 100;

                uint8_t signal_strength = (uint8_t)signal_calc;

                analysis->app->data.reflection_level = signal_strength;
                analysis->app->data.probability = signal_strength;

                // Peak Hold Logic (adjusted for faster updates)
                if(signal_strength >= analysis->app->data.directional_peak) {
                    analysis->app->data.directional_peak = signal_strength;
                } else {
                    // Decay slower relative to update speed (2 units per 100ms = 20 units/sec)
                    if(analysis->app->data.directional_peak > 2) {
                        analysis->app->data.directional_peak -= 2;
                    } else {
                        analysis->app->data.directional_peak = 0;
                    }
                }

            } else {
                // Passive Mode: Probability based on short pulses (camera flash)
                // In passive mode, finding ANY specific pattern is significant.
                // Window is short (100ms).
                uint32_t prob_calc = (modulation_matches * 50); // 2 matches = 100%
                if(prob_calc > 100) prob_calc = 100;

                uint8_t probability = (uint8_t)prob_calc;

                analysis->app->data.reflection_level = 0;
                analysis->app->data.probability = probability;
            }

            // Notification Logic
            uint8_t current_tier = 0;
            if(analysis->app->data.probability > 80) {
                current_tier = 2;
            } else if(analysis->app->data.probability > 40) {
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

            // Reset counters for next window
            pulse_count = 0;
            modulation_matches = 0;
            last_update_tick = furi_get_tick();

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
