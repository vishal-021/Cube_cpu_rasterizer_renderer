#include "display.h" // Added for malloc and free
#include <math.h>

uint32_t* color_buffer = NULL;
SDL_Texture* color_buffer_texture = NULL;

SDL_Window* window = NULL;
SDL_Renderer* renderer = NULL;
int window_width = 800;
int window_height = 600;

bool initialize_window(void) {
    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO)) {
        SDL_Log("Error initializing SDL: %s\n", SDL_GetError());
        return false;
    }

    //Get the primary monitor's ID
    SDL_DisplayID display_id = SDL_GetPrimaryDisplay();

    //Get the current display mode of that monitor
    const SDL_DisplayMode* display_mode = SDL_GetCurrentDisplayMode(display_id);
    
    if (!display_mode) {
        SDL_Log("Could not get display mode: %s\n", SDL_GetError());
        SDL_Quit();
        return false;
    }

    //Set your global width and height variables to match the monitor exactly
    window_width = display_mode->w;
    window_height = display_mode->h;

    // Create the borderless window at monitor resolution (Fake Fullscreen)
    window = SDL_CreateWindow(
        "SDL3 Renderer",
        window_width,
        window_height,
        SDL_WINDOW_BORDERLESS
    );
    
    if (!window) {
        SDL_Log("Error creating SDL window: %s\n", SDL_GetError());
        SDL_Quit();
        return false;
    }
    
    renderer = SDL_CreateRenderer(window, NULL);
    if (!renderer) {
         SDL_Log("Error creating SDL renderer: %s\n", SDL_GetError());
         SDL_DestroyWindow(window);
         SDL_Quit();
         return false;
    }
    SDL_SetWindowFullscreen(window, SDL_WINDOW_FULLSCREEN);

    return true;
}



void clear_color_buffer(uint32_t color) {
    for (int i = 0; i < window_width; i++) {
        for (int j = 0; j < window_height; j++) {
            color_buffer[(j * window_width) + i] = color; 
        }
    }
}

void make_grid(uint32_t color) {//to draw grid 
    for (int i = 0; i < window_width; i+=15) {
        for (int j = 0; j < window_height; j+=15) {
            color_buffer[(j * window_width) + i] = color; 
        }
    }

 
}
void make_pixel(int x,int y,uint32_t color){//draw pixels
    if(x<window_width && y<window_height&& x>=0 && y>=0){
        
        color_buffer[(y * window_width) + x] = color; 
    }
    
}

void make_line(int x0,int y0,int x1,int y1,uint32_t color){//DDA algorithm
    int delta_x=(x1-x0);
    int delta_y=(y1-y0);

    int side_len=abs(delta_x) >= abs(delta_y) ? abs(delta_x) : delta_y;
    float x_inc = delta_x/(float)side_len;
    float y_inc = delta_y/(float)side_len;

    float curr_x=x0;
    float curr_y=y0;

    for(int i=0;i<=side_len;i++){
        make_pixel(round(curr_x),round(curr_y),color);//using pixel to draw  line 
        curr_x+=x_inc;
        curr_y+=y_inc;

    }



}
void make_tri(int x0,int y0,int x1, int y1,int x2,int y2, uint32_t color){//draw triangle for wiremesh
    make_line(x0,y0,x1,y1,color);
    make_line(x1,y1,x2,y2,color);
    make_line(x2,y2,x0,y0,color);


}

void make_rect(int x, int y, int width, int height, uint32_t color) {
    for (int i = 0; i < width; i++) {
        for (int j = 0; j < height; j++) {
            make_pixel(x + i, y + j, color);//drawing pixel for vertices
        }
    }
}

/*void make_circ(int x,int y,int r,uint32_t color) {
    for (int i = x; i < r+x; i++) {
        for (int j = y; j < r+y; j++) {
            int dx = i - x
            int dy = j - y
            if(dx*dx + dy*dy <= r*r){
            color_buffer[(j *window_width) + i] = color;
            }
        }
    }

 
}*/



void render_color_buffer(void) {
    SDL_UpdateTexture(
        color_buffer_texture,
        NULL,
        color_buffer,
        (int)(window_width * sizeof(uint32_t))
    );

    SDL_RenderTexture(renderer, color_buffer_texture, NULL, NULL);
}




void destroy_window(void) {
    if (color_buffer) free(color_buffer);
    if (color_buffer_texture) SDL_DestroyTexture(color_buffer_texture);
    if (renderer) SDL_DestroyRenderer(renderer);
    if (window) SDL_DestroyWindow(window);
    SDL_Quit();
}

