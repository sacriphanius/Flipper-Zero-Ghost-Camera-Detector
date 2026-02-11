#include "ui.h"
#include <gui/elements.h>

void sobe_ui_render_callback(Canvas* canvas, void* context) {
    SobeApp* app = context;
    furi_mutex_acquire(app->data_mutex, FuriWaitForever);

    canvas_clear(canvas);

    if(app->show_splash) {
        uint32_t elapsed = furi_get_tick() - app->splash_start_tick;
        float wave = (elapsed % 1000) / 1000.0f;

        canvas_set_font(canvas, FontPrimary);
        canvas_draw_str_aligned(canvas, 64, 20, AlignCenter, AlignCenter, "SOBE");

        canvas_set_font(canvas, FontSecondary);
        canvas_draw_str_aligned(canvas, 64, 35, AlignCenter, AlignCenter, "by sacriphanius");

        int x_off = (int)(wave * 20);
        canvas_draw_str(canvas, 64 - 48 - x_off, 35, "((");
        canvas_draw_str(canvas, 64 + 48 + x_off, 35, "))");

        int x_off2 = (int)(((elapsed + 500) % 1000) / 1000.0f * 20);
        canvas_draw_str(canvas, 64 - 48 - x_off2, 35, "((");
        canvas_draw_str(canvas, 64 + 48 + x_off2, 35, "))");

    } else {
        canvas_set_font(canvas, FontPrimary);
        canvas_draw_str(canvas, 0, 10, "SOBE");

        canvas_set_font(canvas, FontSecondary);
        canvas_draw_str_aligned(
            canvas, 128, 10, AlignRight, AlignBottom, app->ext_module ? "EXT" : "INT");

        char buffer[32];
        snprintf(buffer, sizeof(buffer), "Ambient: %d%%", app->data.ambient_level);
        canvas_draw_str(canvas, 0, 25, buffer);
        elements_progress_bar(canvas, 70, 18, 50, app->data.ambient_level / 100.0f);

        snprintf(buffer, sizeof(buffer), "Reflect: %d%%", app->data.reflection_level);
        canvas_draw_str(canvas, 0, 38, buffer);
        elements_progress_bar(canvas, 70, 31, 50, app->data.reflection_level / 100.0f);

        canvas_set_font(canvas, FontPrimary);
        snprintf(buffer, sizeof(buffer), "PROBABILITY: %d%%", app->data.probability);
        canvas_draw_str_aligned(canvas, 64, 52, AlignCenter, AlignBottom, buffer);

        canvas_set_font(canvas, FontSecondary);
        canvas_draw_str(
            canvas, 0, 63, (app->mode == SobeModeActive) ? "[ACTIVE SWEEP]" : "[PASSIVE MODE]");
    }

    furi_mutex_release(app->data_mutex);
}

void sobe_ui_input_callback(InputEvent* event, void* context) {
    furi_assert(context);
    FuriMessageQueue* event_queue = context;
    SobeEvent sobe_event = {.type = SobeEventTypeInput, .input = *event};
    furi_message_queue_put(event_queue, &sobe_event, FuriWaitForever);
}
