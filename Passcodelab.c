#include <furi.h>
#include <gui/gui.h>
#include <gui/view_port.h>
#include <input/input.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int digits;
    int selected;
    int attempts;
    int mode;
    char entered[9];
    bool unlocked;
    bool exit;
} PasscodeLab;

static const char* targets[] = {
    "1234",
    "123456",
    "12345678"
};

static void draw_callback(Canvas* canvas, void* context) {
    PasscodeLab* app = context;
    char buffer[40];

    canvas_clear(canvas);
    canvas_set_font(canvas, FontPrimary);
    canvas_draw_str(canvas, 5, 12, "PASSCODE LAB");

    canvas_set_font(canvas, FontSecondary);

    snprintf(buffer, sizeof(buffer), "Length: %d digits", app->digits);
    canvas_draw_str(canvas, 5, 25, buffer);

    snprintf(buffer, sizeof(buffer), "Attempts: %d", app->attempts);
    canvas_draw_str(canvas, 5, 36, buffer);

    snprintf(buffer, sizeof(buffer), "Code: %s", app->entered);
    canvas_draw_str(canvas, 5, 47, buffer);

    if(app->unlocked) {
        canvas_draw_str(canvas, 5, 60, "SIMULATION SUCCESS!");
    } else {
        canvas_draw_str(canvas, 5, 60, "OK: Check  BACK: Exit");
    }
}

static void input_callback(InputEvent* event, void* context) {
    PasscodeLab* app = context;

    if(event->type != InputTypePress) return;

    if(event->key == InputKeyBack) {
        app->exit = true;
        return;
    }

    if(app->unlocked) return;

    if(event->key == InputKeyUp) {
        app->entered[app->selected] =
            app->entered[app->selected] == '9'
                ? '0'
                : app->entered[app->selected] + 1;
    }

    if(event->key == InputKeyDown) {
        app->entered[app->selected] =
            app->entered[app->selected] == '0'
                ? '9'
                : app->entered[app->selected] - 1;
    }

    if(event->key == InputKeyRight) {
        if(app->selected < app->digits - 1)
            app->selected++;
    }

    if(event->key == InputKeyLeft) {
        if(app->selected > 0)
            app->selected--;
    }

    if(event->key == InputKeyOk) {
        app->attempts++;

        if(strcmp(app->entered, targets[app->mode]) == 0) {
            app->unlocked = true;
        }
    }
}

int32_t passcodelab_app(void* p) {
    UNUSED(p);

    PasscodeLab* app = malloc(sizeof(PasscodeLab));
    memset(app, 0, sizeof(PasscodeLab));

    app->digits = 4;
    app->mode = 0;
    memset(app->entered, '0', 8);
    app->entered[8] = '\0';

    Gui* gui = furi_record_open(RECORD_GUI);
    ViewPort* view_port = view_port_alloc();

    view_port_draw_callback_set(view_port, draw_callback, app);
    view_port_input_callback_set(view_port, input_callback, app);

    gui_add_view_port(gui, view_port, GuiLayerFullscreen);

    while(!app->exit) {
        furi_delay_ms(50);
    }

    gui_remove_view_port(gui, view_port);
    view_port_free(view_port);
    furi_record_close(RECORD_GUI);

    free(app);

    return 0;
}
