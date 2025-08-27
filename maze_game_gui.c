#include <SDL2/SDL.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

// 游戏常量
#define MAZE_WIDTH 21
#define MAZE_HEIGHT 21
#define CELL_SIZE 25
#define WINDOW_WIDTH (MAZE_WIDTH * CELL_SIZE + 200)
#define WINDOW_HEIGHT (MAZE_HEIGHT * CELL_SIZE + 100)

// 迷宫元素
#define WALL 1
#define PATH 0
#define PLAYER 2
#define EXIT 3

// 颜色定义
typedef struct {
    Uint8 r, g, b, a;
} Color;

Color COLOR_WALL = {50, 50, 50, 255};      // 深灰色墙壁
Color COLOR_PATH = {240, 240, 240, 255};   // 浅灰色通路
Color COLOR_PLAYER = {0, 150, 255, 255};   // 蓝色玩家
Color COLOR_EXIT = {255, 50, 50, 255};     // 红色出口
Color COLOR_BG = {200, 200, 200, 255};     // 背景色
Color COLOR_TEXT = {0, 0, 0, 255};         // 黑色文字

// 游戏状态
typedef struct {
    int maze[MAZE_HEIGHT][MAZE_WIDTH];
    int playerX, playerY;
    int exitX, exitY;
    int moveCount;
    bool gameWon;
    SDL_Window* window;
    SDL_Renderer* renderer;
} GameState;

// 方向数组
int dx[] = {-1, 0, 1, 0};
int dy[] = {0, 1, 0, -1};

// 初始化SDL
bool initSDL(GameState* game) {
    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        printf("SDL初始化失败: %s\n", SDL_GetError());
        return false;
    }
    
    game->window = SDL_CreateWindow(
        "迷宫游戏 - SDL版本",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        WINDOW_WIDTH,
        WINDOW_HEIGHT,
        SDL_WINDOW_SHOWN
    );
    
    if (!game->window) {
        printf("窗口创建失败: %s\n", SDL_GetError());
        return false;
    }
    
    game->renderer = SDL_CreateRenderer(game->window, -1, SDL_RENDERER_ACCELERATED);
    if (!game->renderer) {
        printf("渲染器创建失败: %s\n", SDL_GetError());
        return false;
    }
    
    return true;
}

// 初始化迷宫
void initMaze(GameState* game) {
    // 全部设为墙
    for (int i = 0; i < MAZE_HEIGHT; i++) {
        for (int j = 0; j < MAZE_WIDTH; j++) {
            game->maze[i][j] = WALL;
        }
    }
    
    // 设置起点和终点
    game->playerX = 1;
    game->playerY = 1;
    game->exitX = MAZE_HEIGHT - 2;
    game->exitY = MAZE_WIDTH - 2;
    game->moveCount = 0;
    game->gameWon = false;
}

// 检查坐标是否有效
bool isValid(int x, int y) {
    return x >= 0 && x < MAZE_HEIGHT && y >= 0 && y < MAZE_WIDTH;
}

// 生成迷宫（递归回溯算法）
void generateMaze(GameState* game, int x, int y) {
    game->maze[x][y] = PATH;
    
    // 随机打乱方向
    int dirs[] = {0, 1, 2, 3};
    for (int i = 0; i < 4; i++) {
        int j = rand() % 4;
        int temp = dirs[i];
        dirs[i] = dirs[j];
        dirs[j] = temp;
    }
    
    // 尝试四个方向
    for (int i = 0; i < 4; i++) {
        int nx = x + dx[dirs[i]] * 2;
        int ny = y + dy[dirs[i]] * 2;
        
        if (isValid(nx, ny) && game->maze[nx][ny] == WALL) {
            game->maze[x + dx[dirs[i]]][y + dy[dirs[i]]] = PATH;
            generateMaze(game, nx, ny);
        }
    }
}

// 设置渲染颜色
void setRenderColor(SDL_Renderer* renderer, Color color) {
    SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, color.a);
}

// 绘制填充矩形
void drawFilledRect(SDL_Renderer* renderer, int x, int y, int w, int h, Color color) {
    setRenderColor(renderer, color);
    SDL_Rect rect = {x, y, w, h};
    SDL_RenderFillRect(renderer, &rect);
}

// 绘制迷宫
void renderMaze(GameState* game) {
    // 清屏
    setRenderColor(game->renderer, COLOR_BG);
    SDL_RenderClear(game->renderer);
    
    // 绘制迷宫
    for (int i = 0; i < MAZE_HEIGHT; i++) {
        for (int j = 0; j < MAZE_WIDTH; j++) {
            int x = j * CELL_SIZE + 10;
            int y = i * CELL_SIZE + 10;
            
            if (game->maze[i][j] == WALL) {
                drawFilledRect(game->renderer, x, y, CELL_SIZE, CELL_SIZE, COLOR_WALL);
            } else {
                drawFilledRect(game->renderer, x, y, CELL_SIZE, CELL_SIZE, COLOR_PATH);
            }
        }
    }
    
    // 绘制出口
    int exitX = game->exitY * CELL_SIZE + 10;
    int exitY = game->exitX * CELL_SIZE + 10;
    drawFilledRect(game->renderer, exitX + 2, exitY + 2, CELL_SIZE - 4, CELL_SIZE - 4, COLOR_EXIT);
    
    // 绘制玩家
    int playerX = game->playerY * CELL_SIZE + 10;
    int playerY = game->playerX * CELL_SIZE + 10;
    drawFilledRect(game->renderer, playerX + 3, playerY + 3, CELL_SIZE - 6, CELL_SIZE - 6, COLOR_PLAYER);
    
    // 绘制信息面板
    int panelX = MAZE_WIDTH * CELL_SIZE + 30;
    drawFilledRect(game->renderer, panelX, 20, 150, 200, COLOR_PATH);
    
    // 这里应该绘制文字，但SDL2需要额外的字体库
    // 为了简化，我们用矩形表示信息
    setRenderColor(game->renderer, COLOR_TEXT);
    SDL_Rect infoRect = {panelX + 10, 30, 130, 20};
    SDL_RenderDrawRect(game->renderer, &infoRect);
    
    if (game->gameWon) {
        drawFilledRect(game->renderer, panelX + 10, 60, 130, 30, COLOR_EXIT);
    }
    
    SDL_RenderPresent(game->renderer);
}

// 移动玩家
bool movePlayer(GameState* game, int dx, int dy) {
    int newX = game->playerX + dx;
    int newY = game->playerY + dy;
    
    if (isValid(newX, newY) && game->maze[newX][newY] != WALL) {
        game->playerX = newX;
        game->playerY = newY;
        game->moveCount++;
        
        // 检查是否到达出口
        if (game->playerX == game->exitX && game->playerY == game->exitY) {
            game->gameWon = true;
        }
        
        return true;
    }
    
    return false;
}

// 处理输入
void handleInput(GameState* game, SDL_Event* event) {
    if (event->type == SDL_KEYDOWN && !game->gameWon) {
        switch (event->key.keysym.sym) {
            case SDLK_w:
            case SDLK_UP:
                movePlayer(game, -1, 0);
                break;
            case SDLK_s:
            case SDLK_DOWN:
                movePlayer(game, 1, 0);
                break;
            case SDLK_a:
            case SDLK_LEFT:
                movePlayer(game, 0, -1);
                break;
            case SDLK_d:
            case SDLK_RIGHT:
                movePlayer(game, 0, 1);
                break;
            case SDLK_r:
                // 重新开始游戏
                initMaze(game);
                generateMaze(game, 1, 1);
                game->maze[1][1] = PATH;
                game->maze[game->exitX][game->exitY] = PATH;
                break;
        }
    }
}

// 清理资源
void cleanup(GameState* game) {
    if (game->renderer) {
        SDL_DestroyRenderer(game->renderer);
    }
    if (game->window) {
        SDL_DestroyWindow(game->window);
    }
    SDL_Quit();
}

int main() {
    srand(time(NULL));
    
    GameState game = {0};
    
    if (!initSDL(&game)) {
        return 1;
    }
    
    // 初始化游戏
    initMaze(&game);
    generateMaze(&game, 1, 1);
    game.maze[1][1] = PATH;
    game.maze[game.exitX][game.exitY] = PATH;
    
    bool running = true;
    SDL_Event event;
    
    printf("迷宫游戏已启动！\n");
    printf("控制说明：\n");
    printf("  WASD 或 方向键 - 移动\n");
    printf("  R - 重新开始\n");
    printf("  关闭窗口 - 退出游戏\n");
    
    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                running = false;
            }
            handleInput(&game, &event);
        }
        
        renderMaze(&game);
        SDL_Delay(16); // 约60FPS
    }
    
    cleanup(&game);
    return 0;
}