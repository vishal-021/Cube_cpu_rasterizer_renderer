#include <stdio.h>
#include <stdbool.h>
#include <SDL3/SDL.h>
#include <stdint.h>
#include <stdlib.h> 
#include "display.h"
#include "vector.h"
#include "mesh.h"

triangle_t triangles_to_render[N_MESH_FACES];

float fov_factor = 640;



vector3_t camera_position ={
    .x=0,
    .y=0,
    .z=-5
};
vector3_t cube_rotation ={.x=0,.y=0,.z=0};



bool is_running = false;
int prev_frame_time = 0;





void setup(void) {

    color_buffer = (uint32_t*)malloc(sizeof(uint32_t) * window_width * window_height);

    color_buffer_texture = SDL_CreateTexture(
        renderer,
        SDL_PIXELFORMAT_ARGB8888,
        SDL_TEXTUREACCESS_STREAMING,
        window_width,
        window_height
    );

    
}

void process_input(void) {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        switch (event.type) {
            case SDL_EVENT_QUIT:
                is_running = false;
                break;
            case SDL_EVENT_KEY_DOWN:
                if (event.key.key == SDLK_ESCAPE) {
                    is_running = false;
                }
                break;
        }
    }
}
vector2_t project (vector3_t point){
    vector2_t projected_point ={
        .x=(fov_factor*point.x)/point.z,
        .y=(fov_factor*point.y)/point.z

    };
    return projected_point;

}

void update(void) {
    // 1. Calculate how much time we need to wait until the target frame time is reached
    Uint64 time_to_wait = FRAME_TARGET_TIME - (SDL_GetTicks() - prev_frame_time);

    // 2. Only delay execution if we are running faster than our target frame time
    if (time_to_wait > 0 && time_to_wait <= FRAME_TARGET_TIME) {
        SDL_Delay((Uint32)time_to_wait);
    }

    // 3. Keep track of the current frame timestamp
prev_frame_time = SDL_GetTicks();

    // 4. Update your object rotation physics
    cube_rotation.x += 0.01;
    cube_rotation.y += 0.01;
    cube_rotation.z += 0.01;

// Loop all faces of mesh
    for (int i = 0; i < N_MESH_FACES; i++) {
        face_t mesh_face = mesh_faces[i];
        vector3_t face_vertices[3];
        face_vertices[0] = mesh_vertices[mesh_face.a - 1];
        face_vertices[1] = mesh_vertices[mesh_face.b - 1];
        face_vertices[2] = mesh_vertices[mesh_face.c - 1];
    
        triangle_t projected_triangle;
    
        // Loop all vertices of face
        for (int j = 0; j < 3; j++) {
     // Process each vertex
        vector3_t transformed_vertex = vect3_rotate_x(face_vertices[j], cube_rotation.x);
        transformed_vertex = vect3_rotate_y(transformed_vertex, cube_rotation.y);
        transformed_vertex = vect3_rotate_z(transformed_vertex, cube_rotation.z);
        transformed_vertex.z -= camera_position.z;
        
        vector2_t projected_point = project(transformed_vertex);

        // Store projected vertex in array (scale and translate)
        projected_point.x += (window_width / 2);
        projected_point.y += (window_height / 2);
        projected_triangle.points[j] = projected_point;
    }
    triangles_to_render[i] = projected_triangle;
}


    // 5. Loop and process your points...
    /*for (int i = 0; i < N_POINTS; i++) {
        vector3_t point = cube_points[i];
        vector3_t transformed_point = vect3_rotate_x(point, cube_rotation.x);
        transformed_point = vect3_rotate_y(transformed_point, cube_rotation.y);
        transformed_point = vect3_rotate_z(transformed_point, cube_rotation.z);
        transformed_point.z -= camera_position.z;
        
        vector2_t projected_point = project(transformed_point);
        projected_points[i] = projected_point;
    }*/
}


void render(void) {
    // 1. Clear the hardware renderer (SDL)

  
    make_grid(0x1A00FF00); 
// Loop all projected triangles and render their points
    for (int i = 0; i < N_MESH_FACES; i++) {
        triangle_t triangle = triangles_to_render[i];
        make_rect(triangle.points[0].x, triangle.points[0].y, 3, 3, 0xFFFFFF00);
        make_rect(triangle.points[1].x, triangle.points[1].y, 3, 3, 0xFFFFFF00);
        make_rect(triangle.points[2].x, triangle.points[2].y, 3, 3, 0xFFFFFF00);

        make_tri(triangle.points[0].x,triangle.points[0].y,//create triangle for respectives points
        triangle.points[1].x,triangle.points[1].y,
        triangle.points[2].x,triangle.points[2].y,0xFFFFFF00);

    }

    render_color_buffer();
    clear_color_buffer(0xFF000000); 

    SDL_RenderPresent(renderer);

}





int main(int argc, char* argv[]) {
    is_running = initialize_window();
    setup();
    

    while (is_running) {
        process_input();
        update();
        render();
    }

    destroy_window(); 
    return 0;
}