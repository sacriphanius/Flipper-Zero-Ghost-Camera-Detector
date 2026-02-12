#pragma once

#include <furi.h>
#include <furi_hal.h>

typedef enum {
    SobeWorkerEventStop,
    SobeWorkerEventModePassive,
    SobeWorkerEventModeActive,
} SobeWorkerEvent;

typedef struct {
    bool level;
    uint32_t duration;
} IrPulse;

typedef struct {
    FuriMessageQueue* event_queue;
    FuriStreamBuffer* pulse_stream;
    FuriThread* thread;
    void* app;
    volatile bool is_active;
} SobeWorker;

SobeWorker* sobe_worker_alloc();
void sobe_worker_free(SobeWorker* worker);
void sobe_worker_start(SobeWorker* worker);
void sobe_worker_stop(SobeWorker* worker);
void sobe_worker_change_mode(SobeWorker* worker, bool active_mode);
