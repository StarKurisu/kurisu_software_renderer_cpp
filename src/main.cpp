#include <stdio.h>
#include <SDL2/SDL.h>
#include <vector>
#define _USE_MATH_DEFINES
#include <math.h>
#include "./constants.h"


using namespace std;

SDL_Window* window;
SDL_Renderer* renderer;

SDL_Event event;

int game_is_running;

float delta_time = 0;

int last_frame_time = 0; // Last frame milliseconds

int init_window(void) {
    if (SDL_Init(SDL_INIT_EVERYTHING) != 0) {
        fprintf(stderr, "Error initializing SDL.\n");
        return 0;
    } 

    window = SDL_CreateWindow("My Title", WIN_X, WIN_Y, WIN_W, WIN_H, SDL_WINDOW_BORDERLESS);
    if (!window) {
        fprintf(stderr, "Error creating SDL Window.\n");
        return 0;
    }
    renderer = SDL_CreateRenderer(window, -1, 0);
    if (!renderer) {
        fprintf(stderr, "Error creating SDL Renderer.\n");
        return 0;
    }

    return 1;
}

void setup() {

}

void input() {
    SDL_PollEvent(&event);

    switch(event.type) {
        case SDL_QUIT:
            game_is_running = 0;
        break;
        case SDL_KEYDOWN:
            if (event.key.keysym.sym == SDLK_ESCAPE) {
                game_is_running = 0;
            }
        break;
        default:

        break;
    }


}

float o_z = 0;

float angle_cube = 0;

void process() {
//DELTA TIME / FIXED TIME STEP

    int time_to_wait = DEF_FRAME_TARGET_TIME - (SDL_GetTicks() - last_frame_time); //CAP
    if (time_to_wait > 0 && time_to_wait <= DEF_FRAME_TARGET_TIME) { //CAP
        SDL_Delay(time_to_wait); //CAP
    } //CAP

    delta_time = (SDL_GetTicks() - last_frame_time) / 1000.0f; //In Seconds. Amount of time ellapsed since last frame
    last_frame_time = SDL_GetTicks(); //Since SDL_Init
    //END
//GAME LOGIC
//So,
int x = 0;
x += 20 * delta_time; //Move 20 px per second 

o_z += 1*delta_time;

angle_cube += 0.5f*M_PI*delta_time;

//END
}

void point(vector<int> v2i) {
    int size = 10;
    SDL_SetRenderDrawColor(renderer, 10, 50, 230, 255);
    SDL_Rect rec = {v2i[0] - size/2, v2i[1] - size/2, size, size};
    SDL_RenderFillRect(renderer, &rec);
}

void line(vector<int> v2f, vector<int>v2f2) {
    int size = 10;
    //SDL_RenderSetScale(renderer, size/2, size/2);
    SDL_SetRenderDrawColor(renderer, 10, 50, 230, 255);
    SDL_RenderDrawLine(renderer, v2f[0], v2f[1], v2f2[0], v2f2[1]);
}

vector<int> screen(vector<float> v2i) {
    // -1..1 => 0..2 => 0..1 => 0..w
    return {(int)((v2i[0] + 1)/2*WIN_W), (int)((1-(v2i[1] + 1)/2)*WIN_H)};
}

vector<float> project(vector<float> v3i) {
    return {(float)(v3i[0]/v3i[2]), (float)(v3i[1]/v3i[2])};
}

vector<float> translate_z(vector<float> vf, float d_z) {
    return {vf[0], vf[1], vf[2] + d_z};
}

vector<float> rotate_xz(vector<float> v3f, float angle) {
    float cosangle = cos(angle);
    float sinangle = sin(angle);
    return {v3f[0]*cosangle-v3f[2]*sinangle,v3f[1],v3f[0]*sinangle+v3f[2]*cosangle};
}



vector<vector<float>> vs = {{0.25f, 0.25f, 0.25f}, {-0.25f, 0.25f, 0.25f}, {-0.25f, -0.25f, 0.25f}, {0.25f, -0.25f, 0.25f},
                            {0.25f, 0.25f, -0.25f}, {-0.25f, 0.25f, -0.25f}, {-0.25f, -0.25f, -0.25f}, {0.25f, -0.25f, -0.25f}};

vector<vector<int>> vf = {{0,1,2,3},{4,5,6,7},{0,4},{1,5},{2,6},{3,7}};

void render() {
    SDL_SetRenderDrawColor(renderer, 255, 168, 164, 255);
    SDL_RenderClear(renderer);

    for (vector<float> vb : vs) {
        //point(screen(project(translate_z(rotate_xz(vb, angle_cube), o_z))));
    }
    for (vector<int> vd : vf) {
        for (int i = 0; i < vd.size(); i++) {
            vector<float> a = vs[vd[i]];
            vector<float> b;
            if (i+1 < vd.size()) {
                b = vs[vd[i+1]];
            } else {
                b = vs[vd[0]];
            }
            line(screen(project(translate_z(rotate_xz(a, angle_cube), o_z))), screen(project(translate_z(rotate_xz(b, angle_cube), o_z))));
        }
    }

    SDL_RenderPresent(renderer);
}

void kill_window() {
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
}

int main () {
    game_is_running = init_window();
    printf("Game Started.\n");
    setup();
    SDL_SetWindowFullscreen(window, 1);
    while (game_is_running) {
        input();
        process();
        render();
    }

    kill_window();

    return 0;
}