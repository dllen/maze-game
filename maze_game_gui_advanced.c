#include <SDL2/SDL.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>
#include <string.h>

// 游戏常量
#define MAZE_WIDTH 21
#define MAZE_HEIGHT 21
#define CELL_SIZE 25
#define WINDOW_WIDTH (MAZE_WIDTH * CELL_SIZE + 250)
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
Color COLOR_TEXT = {0, 0, 0, 255};         // 黑色文字
Color COLOR_WIN = {50, 200, 50, 255};      // 胜利颜色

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
        "迷宫游戏 - 图形界面版",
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

// 简单的5x7像素字体数据
static const unsigned char font5x7[128][7] = {
    [' '] = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
    ['0'] = {0x3E, 0x51, 0x49, 0x45, 0x3E, 0x00, 0x00},
    ['1'] = {0x00, 0x42, 0x7F, 0x40, 0x00, 0x00, 0x00},
    ['2'] = {0x42, 0x61, 0x51, 0x49, 0x46, 0x00, 0x00},
    ['3'] = {0x21, 0x41, 0x45, 0x4B, 0x31, 0x00, 0x00},
    ['4'] = {0x18, 0x14, 0x12, 0x7F, 0x10, 0x00, 0x00},
    ['5'] = {0x27, 0x45, 0x45, 0x45, 0x39, 0x00, 0x00},
    ['6'] = {0x3C, 0x4A, 0x49, 0x49, 0x30, 0x00, 0x00},
    ['7'] = {0x01, 0x71, 0x09, 0x05, 0x03, 0x00, 0x00},
    ['8'] = {0x36, 0x49, 0x49, 0x49, 0x36, 0x00, 0x00},
    ['9'] = {0x06, 0x49, 0x49, 0x29, 0x1E, 0x00, 0x00},
    ['A'] = {0x7E, 0x11, 0x11, 0x11, 0x7E, 0x00, 0x00},
    ['B'] = {0x7F, 0x49, 0x49, 0x49, 0x36, 0x00, 0x00},
    ['C'] = {0x3E, 0x41, 0x41, 0x41, 0x22, 0x00, 0x00},
    ['D'] = {0x7F, 0x41, 0x41, 0x22, 0x1C, 0x00, 0x00},
    ['E'] = {0x7F, 0x49, 0x49, 0x49, 0x41, 0x00, 0x00},
    ['F'] = {0x7F, 0x09, 0x09, 0x09, 0x01, 0x00, 0x00},
    ['G'] = {0x3E, 0x41, 0x49, 0x49, 0x7A, 0x00, 0x00},
    ['H'] = {0x7F, 0x08, 0x08, 0x08, 0x7F, 0x00, 0x00},
    ['I'] = {0x00, 0x41, 0x7F, 0x41, 0x00, 0x00, 0x00},
    ['J'] = {0x20, 0x40, 0x41, 0x3F, 0x01, 0x00, 0x00},
    ['K'] = {0x7F, 0x08, 0x14, 0x22, 0x41, 0x00, 0x00},
    ['L'] = {0x7F, 0x40, 0x40, 0x40, 0x40, 0x00, 0x00},
    ['M'] = {0x7F, 0x02, 0x0C, 0x02, 0x7F, 0x00, 0x00},
    ['N'] = {0x7F, 0x04, 0x08, 0x10, 0x7F, 0x00, 0x00},
    ['O'] = {0x3E, 0x41, 0x41, 0x41, 0x3E, 0x00, 0x00},
    ['P'] = {0x7F, 0x09, 0x09, 0x09, 0x06, 0x00, 0x00},
    ['Q'] = {0x3E, 0x41, 0x51, 0x21, 0x5E, 0x00, 0x00},
    ['R'] = {0x7F, 0x09, 0x19, 0x29, 0x46, 0x00, 0x00},
    ['S'] = {0x46, 0x49, 0x49, 0x49, 0x31, 0x00, 0x00},
    ['T'] = {0x01, 0x01, 0x7F, 0x01, 0x01, 0x00, 0x00},
    ['U'] = {0x3F, 0x40, 0x40, 0x40, 0x3F, 0x00, 0x00},
    ['V'] = {0x1F, 0x20, 0x40, 0x20, 0x1F, 0x00, 0x00},
    ['W'] = {0x3F, 0x40, 0x38, 0x40, 0x3F, 0x00, 0x00},
    ['X'] = {0x63, 0x14, 0x08, 0x14, 0x63, 0x00, 0x00},
    ['Y'] = {0x07, 0x08, 0x70, 0x08, 0x07, 0x00, 0x00},
    ['Z'] = {0x61, 0x51, 0x49, 0x45, 0x43, 0x00, 0x00},
    [':'] = {0x00, 0x36, 0x36, 0x00, 0x00, 0x00, 0x00},
    ['('] = {0x00, 0x1C, 0x22, 0x41, 0x00, 0x00, 0x00},
    [')'] = {0x00, 0x41, 0x22, 0x1C, 0x00, 0x00, 0x00},
    ['-'] = {0x08, 0x08, 0x08, 0x08, 0x08, 0x00, 0x00},
    ['!'] = {0x00, 0x00, 0x5F, 0x00, 0x00, 0x00, 0x00},
};

// 绘制单个字符
void drawChar(SDL_Renderer* renderer, char c, int x, int y, int scale, Color color) {
    if (c < 0 || c >= 128) return;
    
    setRenderColor(renderer, color);
    
    const unsigned char* charData = font5x7[(int)c];
    
    for (int row = 0; row < 7; row++) {
        unsigned char rowData = charData[row];
        for (int col = 0; col < 8; col++) {
            if (rowData & (1 << col)) {
                SDL_Rect pixel = {
                    x + col * scale,
                    y + row * scale,
                    scale,
                    scale
                };
                SDL_RenderFillRect(renderer, &pixel);
            }
        }
    }
}

// 绘制文字
void drawText(GameState* game, const char* text, int x, int y, Color color, int scale) {
    int currentX = x;
    int len = strlen(text);
    
    for (int i = 0; i < len; i++) {
        drawChar(game->renderer, text[i], currentX, y, scale, color);
        currentX += 6 * scale; // 字符宽度 + 间距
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
                // 绘制网格线
                setRenderColor(game->renderer, COLOR_BG);
                SDL_Rect rect = {x, y, CELL_SIZE, CELL_SIZE};
                SDL_RenderDrawRect(game->renderer, &rect);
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
    drawFilledRect(game->renderer, playerX + 4, playerY + 4, CELL_SIZE - 8, CELL_SIZE - 8, COLOR_PLAYER);
    
    // 绘制信息面板
    int panelX = MAZE_WIDTH * CELL_SIZE + 30;
    drawFilledRect(game->renderer, panelX, 20, 200, 300, COLOR_PANEL);
    
    // 绘制标题
    drawText(game, "MAZE GAME", panelX + 10, 30, COLOR_TEXT, 2);
    
    // 绘制游戏信息
    char moveText[50];
    sprintf(moveText, "MOVES: %d", game->moveCount);
    drawText(game, moveText, panelX + 10, 70, COLOR_TEXT, 1);
    
    char posText[50];
    sprintf(posText, "POS: (%d,%d)", game->playerY, game->playerX);
    drawText(game, posText, panelX + 10, 95, COLOR_TEXT, 1);
    
    char targetText[50];
    sprintf(targetText, "EXIT: (%d,%d)", game->exitY, game->exitX);
    drawText(game, targetText, panelX + 10, 120, COLOR_TEXT, 1);
    
    // 绘制控制说明
    drawText(game, "CONTROLS:", panelX + 10, 160, COLOR_TEXT, 1);
    drawText(game, "WASD - MOVE", panelX + 10, 185, COLOR_TEXT, 1);
    drawText(game, "ARROWS - MOVE", panelX + 10, 205, COLOR_TEXT, 1);
    drawText(game, "R - RESTART", panelX + 10, 225, COLOR_TEXT, 1);
    drawText(game, "ESC - EXIT", panelX + 10, 245, COLOR_TEXT, 1);
    
    // 绘制图例
    drawText(game, "LEGEND:", panelX + 10, 280, COLOR_TEXT, 1);
    
    // 玩家图例
    drawFilledRect(game->renderer, panelX + 10, 305, 15, 15, COLOR_PLAYER);
    drawText(game, "PLAYER", panelX + 30, 305, COLOR_TEXT, 1);
    
    // 出口图例
    drawFilledRect(game->renderer, panelX + 10, 325, 15, 15, COLOR_EXIT);
    drawText(game, "EXIT", panelX + 30, 325, COLOR_TEXT, 1);
    
    // 墙壁图例
    drawFilledRect(game->renderer, panelX + 10, 345, 15, 15, COLOR_WALL);
    drawText(game, "WALL", panelX + 30, 345, COLOR_TEXT, 1);
    
    // 通路图例
    drawFilledRect(game->renderer, panelX + 10, 365, 15, 15, COLOR_PATH);
    drawText(game, "PATH", panelX + 30, 365, COLOR_TEXT, 1);
    
    // 如果游戏胜利，显示胜利信息
    if (game->gameWon) {
        drawFilledRect(game->renderer, panelX + 10, 390, 180, 60, COLOR_WIN);
        drawText(game, "YOU WIN!", panelX + 20, 400, COLOR_TEXT, 2);
        char winText[50];
        sprintf(winText, "%d MOVES!", game->moveCount);
        drawText(game, winText, panelX + 20, 425, COLOR_TEXT, 1);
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
    
    printf("图形界面迷宫游戏已启动！\n");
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