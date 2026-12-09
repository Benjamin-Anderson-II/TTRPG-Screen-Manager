#include "window.h"
#include "callbacks.h"
#include "log.h"
#include "rectangle.h"
#include "state.h"
#include "texture.h"

#include <SDL3/SDL_video.h>
#include <stb_image.h>

bool _createWin(Window *win, const char winName[256]) {
    SDL_Window *window = SDL_CreateWindow(winName,
                                          WIN_DEFAULT_WIDTH, WIN_DEFAULT_HEIGHT,
                                          SDL_WINDOW_OPENGL);
    if(!window) return false;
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
    u32 ebo;
    u32 indicies[6] = { 0,1,2, 3,2,1 };
    glCreateBuffers(1, &ebo);
    glNamedBufferStorage(ebo, sizeof(indicies), indicies, 0);
    glVertexArrayElementBuffer(win->rects_vao, ebo);

    glDrawBuffer(GL_BACK);
    glClearColor(1,0,0,1);


    win->window = window;
    win->context = context;
    win->shader_catalog.add_shader("default",
                                   "src/shaders/default.vert",
                                   "src/shaders/default.frag");
    win->width = WIN_DEFAULT_WIDTH;
    win->height = WIN_DEFAULT_HEIGHT;
    win->add_rect(0, 0, win->width, win->height, nullptr);
    memcpy(win->name, winName, 256);

    return true;
}

bool _on_click(void) {
    fprintf(stderr, "BUTTON CLICKED\n");
    return true;
}

bool create_PCWin() {
    Window *PCWin = &win_state.PCWin;
    win_state.activeWindow = PCWin;
    _createWin(PCWin, "Player");
    if(PCWin->window == 0 || PCWin->context == 0) {
        LOG_ERR("Could not initialize PCWin OpenGL Context");
        return false;
    }

    // @Duplication: The player_bg shader is used twice just so that it can have a different texture bound to it.
    //               This is a common enough need that I need to find a better solution than recompiling the same
    //               texture over and over again.
    PCWin->shader_catalog.add_shader("player_background",
                                     "src/shaders/player_bg.vert",
                                     "src/shaders/player_bg.frag");
    PCWin->shader_catalog.add_shader("window",
                                     "src/shaders/player_bg.vert",
                                     "src/shaders/player_bg.frag");
    PCWin->texture_catalog.add_texture("container", "textures/container.jpg");
    PCWin->texture_catalog.add_texture("hills",     "textures/800x600_Wallpaper_Blue_Sky.png");

    PCWin->shader_catalog.get("player_background")->bind_texture(PCWin->texture_catalog.get("container"));
    PCWin->shader_catalog.get("window")           ->bind_texture(PCWin->texture_catalog.get("hills"));

    PCWin->rectangles[0].bind_shader(PCWin->shader_catalog.get("player_background"));

    PCWin->add_rect(200, 150, 400, 300, nullptr);
    PCWin->add_rect(300, 225, 200, 150, PCWin->shader_catalog.get("window"));

    /* Buttons will go here */
    PCWin->add_button(50, 50, 50, 50, _on_click);

    return true;
}
bool create_GMWin() {
    Window *GMWin = &win_state.GMWin;
    win_state.activeWindow = GMWin;
    _createWin(GMWin, "Game Master");
    if(GMWin->window == 0)
        return false;
    return true;
}

Rect* Window::add_rect(u32 x, u32 y, u32 w, u32 h, Shader *shader) {
    if(num_rects >= Window::max_rects) return {};
    rectangles[num_rects++] = Rect::create((void *)this, x, y, w, h, shader);
    return &rectangles[num_rects-1];
}

bool Window::add_button(u32 x, u32 y, u32 w, u32 h, bool (*on_click)(void)) {
    if(num_buttons >= Window::max_buttons) return {};
    buttons[num_buttons] = Rect::create((void *)this, x, y, w, h/* todo: add button shader */);
    btn_onClicks[num_buttons] = on_click;
    num_buttons++;
    return true;
}

void render_window(Window *win) {
    if(win_state.activeWindow != win)
        activate_window(win);
    glClear(GL_COLOR_BUFFER_BIT);
    for(int i = 0; i < win->num_rects; i++) {
        win->rectangles[i].draw();
    }
    for(int i = 0; i < win->num_buttons; i++) {
        win->buttons[i].draw();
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
