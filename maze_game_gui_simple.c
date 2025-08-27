#include <SDL2/SDL.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

// 游戏常量
#define MAZE_WIDTH 21
#define MAZE_HEIGHT 21
#define CELL_SIZE 30
#define WINDOW_WIDTH (MAZE_WIDTH * CELL_SIZE + 300)
#define WINDOW_HEIGHT (MAZE_HEIGHT * CELL_SIZE + 100)

// 迷宫元素
#define WALL 1
#define PATH 0

// 颜色定义
typedef struct {
    Uint8 r, g, b, a;
} Color;

Color COLOR_WALL = {40, 40, 40, 255};      // 深灰色墙壁
Color COLOR_PATH = {250, 250, 250, 255};   // 白色通路
Color COLOR_PLAYER = {50, 150, 255, 255};  // 蓝色玩家
Color COLOR_EXIT = {255, 80, 80, 255};     // 红色出口
Color COLOR_BG = {220, 220, 220, 255};     // 背景色
Color COLOR_PANEL = {180, 180, 180, 255};  // 面板背景
Color COLOR_WIN = {50, 200, 50, 255};      // 胜利颜色
Color COLOR_BORDER = {100, 100, 100, 255}; // 边框颜色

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
        "迷宫游戏 - 简化图形版",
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
    for (int i = 0; i < MAZE_HEIGHT; i++) {
        for (int j = 0; j < MAZE_WIDTH; j++) {
            game->maze[i][j] = WALL;
        }
    }
    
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

// 生成迷宫
void generateMaze(GameState* game, int x, int y) {
    game->maze[x][y] = PATH;
    
    int dirs[] = {0, 1, 2, 3};
    for (int i = 0; i < 4; i++) {
        int j = rand() % 4;
        int temp = dirs[i];
        dirs[i] = dirs[j];
        dirs[j] = temp;
    }
    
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

// 绘制矩形边框
void drawRect(SDL_Renderer* renderer, int x, int y, int w, int h, Color color) {
    setRenderColor(renderer, color);
    SDL_Rect rect = {x, y, w, h};
    SDL_RenderDrawRect(renderer, &rect);
}

// 绘制数字（简单的像素字体）
void drawDigit(SDL_Renderer* renderer, int digit, int x, int y, int size, Color color) {
    setRenderColor(renderer, color);
    
    // 简单的7段数码管样式数字
    int patterns[10][7] = {
        {1,1,1,1,1,1,0}, // 0
        {0,1,1,0,0,0,0}, // 1
        {1,1,0,1,1,0,1}, // 2
        {1,1,1,1,0,0,1}, // 3
        {0,1,1,0,0,1,1}, // 4
        {1,0,1,1,0,1,1}, // 5
        {1,0,1,1,1,1,1}, // 6
        {1,1,1,0,0,0,0}, // 7
        {1,1,1,1,1,1,1}, // 8
        {1,1,1,1,0,1,1}  // 9
    };
    
    if (digit < 0 || digit > 9) return;
    
    int* pattern = patterns[digit];
    int segSize = size / 3;
    
    // 绘制7段
    if (pattern[0]) { // 顶部
        SDL_Rect rect = {x, y, size, segSize/2};
        SDL_RenderFillRect(renderer, &rect);
    }
    if (pattern[1]) { // 右上
        SDL_Rect rect = {x + size - segSize/2, y, segSize/2, size/2};
        SDL_RenderFillRect(renderer, &rect);
    }
    if (pattern[2]) { // 右下
        SDL_Rect rect = {x + size - segSize/2, y + size/2, segSize/2, size/2};
        SDL_RenderFillRect(renderer, &rect);
    }
    if (pattern[3]) { // 底部
        SDL_Rect rect = {x, y + size - segSize/2, size, segSize/2};
        SDL_RenderFillRect(renderer, &rect);
    }
    if (pattern[4]) { // 左下
        SDL_Rect rect = {x, y + size/2, segSize/2, size/2};
        SDL_RenderFillRect(renderer, &rect);
    }
    if (pattern[5]) { // 左上
        SDL_Rect rect = {x, y, segSize/2, size/2};
        SDL_RenderFillRect(renderer, &rect);
    }
    if (pattern[6]) { // 中间
        SDL_Rect rect = {x, y + size/2 - segSize/4, size, segSize/2};
        SDL_RenderFillRect(renderer, &rect);
    }
}

// 绘制数字
void drawNumber(SDL_Renderer* renderer, int number, int x, int y, int digitSize, Color color) {
    if (number == 0) {
        drawDigit(renderer, 0, x, y, digitSize, color);
        return;
    }
    
    char numStr[20];
    sprintf(numStr, "%d", number);
    int len = strlen(numStr);
    
    for (int i = 0; i < len; i++) {
        int digit = numStr[i] - '0';
        drawDigit(renderer, digit, x + i * (digitSize + 5), y, digitSize, color);
    }
}

// 绘制游戏界面
void renderGame(GameState* game) {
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
                drawRect(game->renderer, x, y, CELL_SIZE, CELL_SIZE, COLOR_BG);
            }
        }
    }
    
    // 绘制出口
    int exitX = game->exitY * CELL_SIZE + 10;
    int exitY = game->exitX * CELL_SIZE + 10;
    drawFilledRect(game->renderer, exitX + 3, exitY + 3, CELL_SIZE - 6, CELL_SIZE - 6, COLOR_EXIT);
    
    // 绘制玩家
    int playerX = game->playerY * CELL_SIZE + 10;
    int playerY = game->playerX * CELL_SIZE + 10;
    drawFilledRect(game->renderer, playerX + 5, playerY + 5, CELL_SIZE - 10, CELL_SIZE - 10, COLOR_PLAYER);
    
    // 绘制信息面板
    int panelX = MAZE_WIDTH * CELL_SIZE + 30;
    drawFilledRect(game->renderer, panelX, 20, 250, 400, COLOR_PANEL);
    drawRect(game->renderer, panelX, 20, 250, 400, COLOR_BORDER);
    
    // 绘制标题区域
    drawFilledRect(game->renderer, panelX + 10, 30, 230, 40, COLOR_PATH);
    drawRect(game->renderer, panelX + 10, 30, 230, 40, COLOR_BORDER);
    
    // 绘制游戏信息
    // 移动次数
    drawFilledRect(game->renderer, panelX + 10, 90, 230, 30, COLOR_PATH);
    drawRect(game->renderer, panelX + 10, 90, 230, 30, COLOR_BORDER);
    drawNumber(game->renderer, game->moveCount, panelX + 20, 95, 20, COLOR_WALL);
    
    // 当前位置
    drawFilledRect(game->renderer, panelX + 10, 140, 230, 30, COLOR_PATH);
    drawRect(game->renderer, panelX + 10, 140, 230, 30, COLOR_BORDER);
    drawNumber(game->renderer, game->playerY, panelX + 20, 145, 15, COLOR_WALL);
    drawNumber(game->renderer, game->playerX, panelX + 60, 145, 15, COLOR_WALL);
    
    // 目标位置
    drawFilledRect(game->renderer, panelX + 10, 190, 230, 30, COLOR_PATH);
    drawRect(game->renderer, panelX + 10, 190, 230, 30, COLOR_BORDER);
    drawNumber(game->renderer, game->exitY, panelX + 20, 195, 15, COLOR_EXIT);
    drawNumber(game->renderer, game->exitX, panelX + 60, 195, 15, COLOR_EXIT);
    
    // 绘制控制说明区域
    drawFilledRect(game->renderer, panelX + 10, 240, 230, 100, COLOR_PATH);
    drawRect(game->renderer, panelX + 10, 240, 230, 100, COLOR_BORDER);
    
    // 绘制图例
    int legendY = 360;
    
    // 玩家图例
    drawFilledRect(game->renderer, panelX + 20, legendY, 20, 20, COLOR_PLAYER);
    drawRect(game->renderer, panelX + 20, legendY, 20, 20, COLOR_BORDER);
    
    // 出口图例
    drawFilledRect(game->renderer, panelX + 60, legendY, 20, 20, COLOR_EXIT);
    drawRect(game->renderer, panelX + 60, legendY, 20, 20, COLOR_BORDER);
    
    // 墙壁图例
    drawFilledRect(game->renderer, panelX + 100, legendY, 20, 20, COLOR_WALL);
    
    // 通路图例
    drawFilledRect(game->renderer, panelX + 140, legendY, 20, 20, COLOR_PATH);
    drawRect(game->renderer, panelX + 140, legendY, 20, 20, COLOR_BORDER);
    
    // 如果游戏胜利，显示胜利信息
    if (game->gameWon) {
        drawFilledRect(game->renderer, panelX + 10, 280, 230, 60, COLOR_WIN);
        drawRect(game->renderer, panelX + 10, 280, 230, 60, COLOR_BORDER);
        
        // 显示胜利和步数
        drawNumber(game->renderer, game->moveCount, panelX + 20, 300, 25, COLOR_PATH);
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
        
        if (game->playerX == game->exitX && game->playerY == game->exitY) {
            game->gameWon = true;
        }
        
        return true;
    }
    
    return false;
}

// 重新开始游戏
void restartGame(GameState* game) {
    initMaze(game);
    generateMaze(game, 1, 1);
    game->maze[1][1] = PATH;
    game->maze[game->exitX][game->exitY] = PATH;
}

// 处理输入
bool handleInput(GameState* game, SDL_Event* event) {
    if (event->type == SDL_QUIT) {
        return false;
    }
    
    if (event->type == SDL_KEYDOWN) {
        switch (event->key.keysym.sym) {
            case SDLK_ESCAPE:
                return false;
            case SDLK_r:
                restartGame(game);
                break;
            case SDLK_w:
            case SDLK_UP:
                if (!game->gameWon) movePlayer(game, -1, 0);
                break;
            case SDLK_s:
            case SDLK_DOWN:
                if (!game->gameWon) movePlayer(game, 1, 0);
                break;
            case SDLK_a:
            case SDLK_LEFT:
                if (!game->gameWon) movePlayer(game, 0, -1);
                break;
            case SDLK_d:
            case SDLK_RIGHT:
                if (!game->gameWon) movePlayer(game, 0, 1);
                break;
        }
    }
    
    return true;
}

// 清理资源
void cleanup(GameState* game) {
    if (game->renderer) SDL_DestroyRenderer(game->renderer);
    if (game->window) SDL_DestroyWindow(game->window);
    SDL_Quit();
}

int main() {
    srand(time(NULL));
    
    GameState game = {0};
    
    if (!initSDL(&game)) {
        return 1;
    }
    
    // 初始化游戏
    restartGame(&game);
    
    bool running = true;
    SDL_Event event;
    
    printf("简化图形界面迷宫游戏已启动！\n");
    printf("控制说明:\n");
    printf("  WASD 或 方向键 - 移动\n");
    printf("  R - 重新开始\n");
    printf("  ESC - 退出\n");
    printf("在游戏窗口中使用键盘控制。\n");
    
    while (running) {
        while (SDL_PollEvent(&event)) {
            running = handleInput(&game, &event);
        }
        
        renderGame(&game);
        SDL_Delay(16); // 约60FPS
    }
    
    cleanup(&game);
    return 0;
}