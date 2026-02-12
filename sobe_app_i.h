#pragma once

#include <furi.h>
#include <furi_hal.h>
#include <gui/gui.h>
#include <gui/scene_manager.h>
#include <gui/view_dispatcher.h>
#include <notification/notification_messages.h>

#define SOBE_WORKER_STACK_SIZE   1024
#define SOBE_ANALYSIS_STACK_SIZE 1024

typedef enum {
    SobeEventTypeInput,
} SobeEventType;

typedef struct {
    SobeEventType type;
    InputEvent input;
} SobeEvent;

typedef enum {
    SobeModePassive,
    SobeModeActive,
} SobeMode;

typedef enum {
    SobeHwInternalLoop,
    SobeHwExternalTX,
    SobeHwExternalRX,
} SobeHwConfig;

typedef struct {
    uint8_t ambient_level;
    uint8_t reflection_level;
    uint8_t probability;
    uint8_t directional_peak;
} SobeData;

typedef struct {
    Gui* gui;
    NotificationApp* notifications;
    ViewDispatcher* view_dispatcher;
    FuriThread* worker_thread;
    FuriThread* analysis_thread;
    FuriMutex* data_mutex;

    SobeData data;
    SobeMode mode;
    SobeHwConfig hw_config;
    bool ext_module;
    bool is_running;
    bool show_splash;
    bool show_hw_select;
    uint32_t splash_start_tick;
    uint32_t last_detection_tick;
    uint8_t last_notification_probability;
} SobeApp;

int32_t sobe_app(void* p);
