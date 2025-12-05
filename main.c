#include <stdio.h>
#include <SDL2/SDL.h>
#include <stdbool.h>

#define WIDTH 960
#define HEIGHT 960
#define SQUARE 6

#define ROWS WIDTH/SQUARE
#define COLUMNS HEIGHT/SQUARE
#define GRID_SIZE 1

#define COLOR_WHITE 0xFFFFFFFF
#define COLOR_BLACK 0x00000000
#define COLOR_GREYISH 0x292929

struct Cell {
    struct SDL_Rect cell;
    bool is_alive;
};

struct Cell cells[ROWS][COLUMNS];

void initCells();
void drawGrid(SDL_Surface* surface);
void drawSquare(SDL_Surface* surface, int mX, int mY, Uint32 color);
void checkNextLife(int rowIndex, int colIndex);
void draw(SDL_Surface* surface, struct Cell cell);
void clear(SDL_Surface* surface);

int main() {
    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        printf("%s%s", "Could not initialize SDL video: ", SDL_GetError());
        return 1;
    }

    SDL_Window* window = SDL_CreateWindow("Conway\'s Game of Life!",
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
        WIDTH, HEIGHT, 0);
    
    if (!window) {
        printf("%s%s", "Could not initialize SDL Window: ", SDL_GetError());
        return 1;
    }

    SDL_Surface* surface = SDL_GetWindowSurface(window);
    initCells();

    const Uint8* keys = SDL_GetKeyboardState(NULL);
    bool running = true;
    bool playing = false;
    

    SDL_Event event;

    while (running) {
        while (SDL_PollEvent(&event)) {
            switch(event.type){
                case SDL_QUIT:
                    running = false;
                break;
                
                case SDL_MOUSEMOTION:
                    if (playing) {
                        break;
                    }

                    bool shiftDown = keys[SDL_SCANCODE_LSHIFT] || keys[SDL_SCANCODE_RSHIFT];
                    bool ctrlDown = keys[SDL_SCANCODE_LCTRL] || keys[SDL_SCANCODE_RCTRL];

                    if (shiftDown) {
                        drawSquare(surface, event.motion.x, event.motion.y, COLOR_WHITE);
                    } 
                    
                    else if (ctrlDown) {
                        drawSquare(surface, event.motion.x, event.motion.y, COLOR_BLACK);
                    }
                break;

                case SDL_KEYDOWN:
                    if (event.key.keysym.sym == SDLK_SPACE) {
                        playing = !playing;
                    }

                    else if (event.key.keysym.sym == SDLK_c) {
                        clear(surface);
                    }
                break;
            }
        }

        if (playing) {
            for (int i = 0 ; i < ROWS ; i++) {
                for (int j = 0 ; j < COLUMNS ; j++) {
                    checkNextLife(i, j);
                    draw(surface, cells[i][j]);
                }
            }
        }

        drawGrid(surface);
        SDL_UpdateWindowSurface(window);
        SDL_Delay(16);
    }

    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}

void initCells() {
    
    for (int col = 0 ; col < ROWS ; col++) {
    
        for (int row = 0 ; row < COLUMNS ; row++) {
    
            SDL_Rect square = (struct SDL_Rect) {SQUARE * col, SQUARE * row, SQUARE, SQUARE};
            cells[row][col].cell = square;
            cells[row][col].is_alive = false;
        }
    }
}


void drawCells(SDL_Surface* surface) {

    for (int i = 0 ; i < ROWS ; i++) {
        
        for (int j = 0 ; j < COLUMNS ; j++) {
        
            SDL_FillRect(surface, &cells[i][j].cell, COLOR_BLACK);
        }
    }
}


void drawGrid(SDL_Surface* surface) {

    for (int i = 0 ; i < COLUMNS ; i++) {
    
        SDL_Rect vertical_line = (struct SDL_Rect) {i*SQUARE, 0, GRID_SIZE, HEIGHT}; 
        SDL_FillRect(surface, &vertical_line, COLOR_GREYISH); 
    }

    for (int j = 0 ; j < ROWS ; j++) {
    
        SDL_Rect horizontal_line = (struct SDL_Rect) {0, j*SQUARE, WIDTH, GRID_SIZE}; 
        SDL_FillRect(surface, &horizontal_line, COLOR_GREYISH); 
    }
}


void drawSquare(SDL_Surface* surface, int mX, int mY, Uint32 color) {

    int x = mX - (mX % SQUARE);
    int y = mY - (mY % SQUARE);

    int col = x / SQUARE;
    int row = y / SQUARE;
    
    if (color == COLOR_BLACK) {
        cells[row][col].is_alive = false;
    }

    else {
        cells[row][col].is_alive = true;
    }

    SDL_FillRect(surface, &cells[row][col].cell, color);

}

void checkNextLife(int rowIndex, int colIndex) {
    /*  RULES!!!

    1. If a cell has fewer than 2 alive neighbours then it will die!
    2. If it has > 4 alive neighbours then it will die! */

    int aliveNeighbours = 0;

    for (int i = rowIndex - 1; i <= rowIndex + 1; i++) {
        for (int j = colIndex - 1; j <= colIndex + 1; j++) {
            if (i < 0 || j < 0 || i >= ROWS || j >= COLUMNS) continue;
            if (i == rowIndex && j == colIndex) continue;
            if (cells[i][j].is_alive) aliveNeighbours++;
        }
    }

    bool alive = cells[rowIndex][colIndex].is_alive;
    bool next = alive;

    if (alive) {
        if (aliveNeighbours < 2 || aliveNeighbours > 3)
            next = false;
    }
    
    else {
        if (aliveNeighbours == 3)
            next = true;
    }

    cells[rowIndex][colIndex].is_alive = next;
}


void draw(SDL_Surface* surface, struct Cell cell) {
    if (cell.is_alive) {
        SDL_FillRect(surface, &cell.cell, COLOR_WHITE);
    }

    else {
        SDL_FillRect(surface, &cell.cell, COLOR_BLACK);
    }
}

void clear(SDL_Surface* surface) { 
    for (int i = 0 ; i < ROWS ; i++) {
        for (int j = 0 ; j < COLUMNS ; j++) {
            cells[i][j].is_alive = false;

            SDL_FillRect(surface, &cells[i][j].cell, COLOR_BLACK);
        }
    }

}