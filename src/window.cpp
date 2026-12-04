#include "window.h"
#include "callbacks.h"
#include "log.h"
#include "rectangle.h"
#include "state.h"
#include "texture.h"

#include <SDL3/SDL_video.h>
#include <glad/gl.h>
#include <stb_image.h>

#include <cstring>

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
    GLuint ebo;
    GLuint indicies[6] = { 0,1,2, 3,2,1 };
    glCreateBuffers(1, &ebo);
    glNamedBufferStorage(ebo, sizeof(indicies), indicies, 0);
    glVertexArrayElementBuffer(win->rects_vao, ebo);

    glDrawBuffer(GL_BACK);
    glClearColor(1,0,0,1);

    win->window = window;
    win->context = context;
    win->rectangles[0] = Rectangle::create();
    win->num_rects = 1;
    win->width = WIN_DEFAULT_WIDTH;
    win->height = WIN_DEFAULT_HEIGHT;
    memcpy(win->name, winName, 256);

    return true;
}

bool create_PCWin() {
    Window *PCWin = &win_state.PCWin;
    win_state.activeWindow = PCWin;
    _createWin(PCWin, "Player");
    if(PCWin->window == 0) {
        LOG_ERR("PCWin->window is 0");
        return false;
    }

    create_shader("src/shaders/player_vertex.glsl", "src/shaders/player_fragment.glsl");
    create_shader("src/shaders/rectangle_default_vertex.glsl", "src/shaders/rectangle_default_fragment.glsl");
    create_shader("src/shaders/player_vertex.glsl", "src/shaders/player_fragment.glsl");

    create_texture("textures/container.jpg");
    create_texture("textures/800x600_Wallpaper_Blue_Sky.png");

    PCWin->shaders[0].bind_texture(&PCWin->textures[0]);
    PCWin->shaders[2].bind_texture(&PCWin->textures[1]);

    PCWin->rectangles[0].bind_shader(&PCWin->shaders[0]);

    PCWin->rectangles[1] = Rectangle::create(.25, .25, .5, .5);
    PCWin->rectangles[1].bind_shader(&PCWin->shaders[1]);
    PCWin->num_rects++;

    PCWin->rectangles[2] = Rectangle::create(.375, .375, .25, .25);
    PCWin->rectangles[2].bind_shader(&PCWin->shaders[2]);
    PCWin->num_rects++;
    return true;
}
bool create_GMWin() {
    Window *GMWin = &win_state.GMWin;
    win_state.activeWindow = GMWin;
    _createWin(GMWin, "Game Master");
    if(GMWin->window == 0)
        return false;
    create_shader("src/shaders/rectangle_default_vertex.glsl", "src/shaders/rectangle_default_fragment.glsl");
    GMWin->rectangles[0].bind_shader(&win_state.GMWin.shaders[0]);
    return true;
}

void render_window(Window *win) {
    if(win_state.activeWindow != win)
        activate_window(win);
    glClear(GL_COLOR_BUFFER_BIT);
    for(int i = 0; i < win->num_rects; i++) {
        win->rectangles[i].draw();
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
