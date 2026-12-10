#include "window.h"
#include "callbacks.h"
#include "glad/gl.h"
#include "log.h"
#include "rectangle.h"
#include "state.h"
#include "texture.h"

#include <SDL3/SDL_video.h>
#include <stb_image.h>

bool _createWin(Window *win, const char winName[256], bool share) {
    SDL_Window *window = SDL_CreateWindow(winName,
                                          WIN_DEFAULT_WIDTH, WIN_DEFAULT_HEIGHT,
                                          SDL_WINDOW_OPENGL);
    if(!window) return false;

    if(share)
        SDL_GL_SetAttribute(SDL_GL_SHARE_WITH_CURRENT_CONTEXT, 1);
    SDL_GLContext context = SDL_GL_CreateContext(window);
    gladLoadGL((GLADloadfunc)SDL_GL_GetProcAddress);

    glEnable(GL_TEXTURE_2D);
    glEnable(GL_DEBUG_OUTPUT);
    glEnable(GL_DEBUG_OUTPUT_SYNCHRONOUS);
    glDebugMessageCallback(GL_DebugCallback, nullptr);
    glDebugMessageControl(GL_DONT_CARE, GL_DONT_CARE, GL_DONT_CARE,             0, nullptr, GL_FALSE);
    glDebugMessageControl(GL_DONT_CARE, GL_DONT_CARE, GL_DEBUG_SEVERITY_MEDIUM, 0, nullptr, GL_TRUE);
    glDebugMessageControl(GL_DONT_CARE, GL_DONT_CARE, GL_DEBUG_SEVERITY_HIGH,   0, nullptr, GL_TRUE);

    glCreateVertexArrays(1, &win->rects_vao);
    glBindVertexArray(win->rects_vao);

    glDrawBuffer(GL_BACK);
    glClearColor(1,0,0,1);


    win->window = window;
    win->context = context;
    win->id = SDL_GetWindowID(window);
    win->width = WIN_DEFAULT_WIDTH;
    win->height = WIN_DEFAULT_HEIGHT;
    strcpy(win->name, winName);

    return true;
}

bool _on_click_gm(void) {
    fprintf(stderr, "GM BUTTON CLICKED\n");
    return true;
}
bool _on_click_pc(void) {
    fprintf(stderr, "PC BUTTON CLICKED\n");
    return true;
}

// annoyingly I need to half-bake this if I don't want to be duplicating memory
bool init_GMWin() {
    return _createWin(&ctx_mngr.GMWin, "Game Master", false);
}
bool init_PCWin() {
    return _createWin(&ctx_mngr.PCWin, "Players", true);
}

bool setup_background(Window *win, Texture *bg_texture) {
    // Can't call Rect::create() because we don't want to create a new vbo, but
    // we still want to bind and format it, which is not an option in Rect::create()

    glVertexArrayVertexBuffer(win->rects_vao, 0, ctx_mngr.background_vbo, 0, 4*sizeof(f32));
    glVertexArrayBindingDivisor(win->rects_vao, 0, 0);

    glVertexArrayAttribBinding(win->rects_vao, 0, 0);
    glVertexArrayAttribFormat(win->rects_vao, 0, 2, GL_FLOAT, GL_FALSE, 0);
    glEnableVertexArrayAttrib(win->rects_vao, 0);

    glVertexArrayAttribBinding(win->rects_vao, 1, 0);
    glVertexArrayAttribFormat(win->rects_vao, 1, 2, GL_FLOAT, GL_TRUE, 2*sizeof(f32));
    glEnableVertexArrayAttrib(win->rects_vao, 1);

    // Now that it's bound to the vao, put it in a Rect so we can
    // loop through it with .render_window()
    win->rect_stack[0] = Rect {
        .p0      = uvec2(0,0),
        .p1      = uvec2(win->width, win->height),
        .shader  = ctx_mngr.shader_catalog.get("texture_fill"),
        .texture = bg_texture,
        .vbo     = ctx_mngr.background_vbo,
    };
    win->num_rects++;

    fprintf(stderr, "setup_background: VBO: %d\n", ctx_mngr.background_vbo);

    return true;
}

bool fill_GMWin() {
    Window *win = &ctx_mngr.GMWin;
    activate_window(win);
    glBindBuffer(GL_ARRAY_BUFFER, ctx_mngr.rects_ebo);
    glVertexArrayElementBuffer(win->rects_vao, ctx_mngr.rects_ebo);
    setup_background(win, ctx_mngr.texture_catalog.get("container"));

    win->add_button(50, 50, 50, 50, _on_click_gm);
    return true;
}
bool fill_PCWin() {
    Window *win = &ctx_mngr.PCWin;
    activate_window(win);
    glBindBuffer(GL_ARRAY_BUFFER, ctx_mngr.rects_ebo);
    glVertexArrayElementBuffer(win->rects_vao, ctx_mngr.rects_ebo);
    setup_background(win, ctx_mngr.texture_catalog.get("800x600_Wallpaper_Blue_Sky"));

    win->add_button(200, 200, 50, 50, _on_click_pc);
    return true;
}

Rect* Window::add_rect(u32 x, u32 y, u32 w, u32 h, Shader *shader) {
    if(num_rects >= Window::max_rects) return {};
    rect_stack[num_rects++] = Rect::create((void *)this, x, y, w, h, shader);
    return &rect_stack[num_rects-1];
}

bool Window::add_button(u32 x, u32 y, u32 w, u32 h, bool (*on_click)(void)) {
    if(num_buttons >= Window::max_buttons) return {};
    button_stack[num_buttons] = Rect::create((void *)this, x, y, w, h/* todo: add button shader */);
    btn_onClicks[num_buttons] = on_click;
    num_buttons++;
    return true;
}

void render_window(Window *win) {
    if(ctx_mngr.activeWindow != win)
        activate_window(win);
    glClear(GL_COLOR_BUFFER_BIT);
    for(int i = 0; i < win->num_rects; i++) {
        win->rect_stack[i].draw();
    }
    for(int i = 0; i < win->num_buttons; i++) {
        win->button_stack[i].draw();
    }
    SDL_GL_SwapWindow(win->window);
}

void destroy_window(Window *win) {
    if(win->context)
        SDL_GL_DestroyContext(win->context);
    if(win->window)
        SDL_DestroyWindow(win->window);
    if(win->rects_vao)
        glDeleteVertexArrays(1, &win->rects_vao);
}
