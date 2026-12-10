#include <cstdio>
#include <glad/gl.h>
#include "state.h"
#include <dirent.h>
#include "log.h"

bool fill_texture_catalog() {
    const char *texture_dir_path = "textures/";
    struct dirent *de;

    DIR *dr = opendir(texture_dir_path);

    if(dr == NULL) {
        LOG_ERR("Failed to open directory: {}", texture_dir_path);
        return false;
    }
    while ((de = readdir(dr)) != NULL) {
        // filter out the . and .. directories
        if(de->d_name[0] == '.') continue;
        // get substr w/o extension
        u16 i = 0;
        u16 j = 0;
        u16 ex_off;
        char full_path[256];

        // push contents of texture_dir_path into full_path
        for(char c = texture_dir_path[i]; c != '\0'; c = texture_dir_path[++i])
            full_path[i] = c;

        // get the last instance of '.' in the file name
        // while pushing contents of de->d_name into full_path
        for(char c = de->d_name[j]; c != '\0'; c = de->d_name[++j]) {
            if(c == '.') ex_off = j;
            full_path[i+j] = c;
        }
        full_path[i+j] = '\0';      // just make sure its null terminated
        de->d_name[ex_off] = '\0';  // cut off the extension for the name
        ctx_mngr.texture_catalog.add_texture(de->d_name, full_path);
        ctx_mngr.num_txtrs++;
    }
    closedir(dr);
    return true;
}

// The Shaders directory has a very particular naming system that is
// designed to make this process easier:
// src/shaders/
// `----------> shader_name/
//              |----------> vert.glsl
//              `----------> frag.glsl
bool fill_shader_catalog() {
    const char *shader_dir_path = "src/shaders/";
    struct dirent *de;

    DIR *dr = opendir(shader_dir_path);

    if(dr == NULL) {
        LOG_ERR("Failed to open directory: {}", shader_dir_path);
        return false;
    }
    while((de = readdir(dr)) != NULL) {
        if(de->d_name[0] == '.') continue;
        u16 i = 0;
        u16 j = 0;
        u8  k = 0;
        char vert_path[256];
        char frag_path[256];
        const char *vert = "vert.glsl";
        const char *frag = "frag.glsl";
        for(char c = shader_dir_path[i]; c != '\0'; c = shader_dir_path[++i]) {
            vert_path[i] = c;
            frag_path[i] = c;
        }
        for(char c = de->d_name[j]; c != '\0'; c = de->d_name[++j]) {
            vert_path[i+j] = c;
            frag_path[i+j] = c;
        }
        vert_path[i+j] = '/';
        frag_path[i+j] = '/';
        j++; // to account for the new '/'
        for(; k < 9; k++) { // vert & frag are 9 chars long
            vert_path[i+j+k] = vert[k];
            frag_path[i+j+k] = frag[k];
        }
        vert_path[i+j+k] = '\0';
        frag_path[i+j+k] = '\0';
        ctx_mngr.shader_catalog.add_shader(de->d_name, vert_path, frag_path);
        ctx_mngr.num_shdrs++;
    }
    closedir(dr);
    return true;
}

bool init_state() {
    u32 rects_ebo;
    u32 background_vbo;
    u32 indicies[6] = { 0,1,2, 3,2,1 };
    f32 fullscreen_verts[16] = {-1,-1,0,0,
                                 1,-1,1,0,
                                -1, 1,0,1,
                                 1, 1,1,1};

    init_GMWin(); // We need to open an OpenGL context before we can do anything.
    // init_PCWin(); // and this is just for symmetry

    fill_texture_catalog();
    fill_shader_catalog();

    glCreateBuffers(1, &rects_ebo);
    glNamedBufferStorage(rects_ebo, sizeof(indicies), indicies, 0);
    ctx_mngr.rects_ebo = rects_ebo;

    glCreateBuffers(1, &background_vbo);
    glNamedBufferStorage(background_vbo, sizeof(fullscreen_verts), fullscreen_verts, 0);
    ctx_mngr.background_vbo = background_vbo;

    fill_GMWin();
    // fill_PCWin();
    return true;
}
