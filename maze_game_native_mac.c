#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>
#include <unistd.h>
#include <termios.h>
#include <sys/ioctl.h>

// ANSI颜色代码
#define RESET   "\033[0m"
#define BLACK   "\033[30m"
#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define BLUE    "\033[34m"
#define MAGENTA "\033[35m"
#define CYAN    "\033[36m"
#define WHITE   "\033[37m"
#define BOLD    "\033[1m"
#define BG_BLACK   "\033[40m"
#define BG_RED     "\033[41m"
#define BG_GREEN   "\033[42m"
#define BG_YELLOW  "\033[43m"
#define BG_BLUE    "\033[44m"
#define BG_MAGENTA "\033[45m"
#define BG_CYAN    "\033[46m"
#define BG_WHITE   "\033[47m"

// 游戏常量
#define MAZE_WIDTH 21
#define MAZE_HEIGHT 21
#define WALL 1
#define PATH 0

// 游戏状态
typedef struct {
    int maze[MAZE_HEIGHT][MAZE_WIDTH];
    int playerX, playerY;
    int exitX, exitY;
    int moveCount;
    bool gameWon;
    struct termios oldTermios;
} GameState;

// 方向数组
int dx[] = {-1, 0, 1, 0};
int dy[] = {0, 1, 0, -1};

// 设置终端为原始模式
void enableRawMode(GameState* game) {
    tcgetattr(STDIN_FILENO, &game->oldTermios);
    struct termios raw = game->oldTermios;
    raw.c_lflag &= ~(ECHO | ICANON);
    raw.c_cc[VMIN] = 1;
    raw.c_cc[VTIME] = 0;
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw);
}

// 恢复终端模式
void disableRawMode(GameState* game) {
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &game->oldTermios);
}

// 清屏并移动光标到左上角
void clearScreen() {
    printf("\033[2J\033[H");
    fflush(stdout);
}

// 移动光标到指定位置
void moveCursor(int row, int col) {
    printf("\033[%d;%dH", row, col);
}

// 隐藏光标
void hideCursor() {
    printf("\033[?25l");
    fflush(stdout);
}

// 显示光标
void showCursor() {
    printf("\033[?25h");
    fflush(stdout);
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

// 绘制边框
void drawBorder(int startRow, int startCol, int width, int height, const char* color) {
    printf("%s", color);
    
    // 顶部边框
    moveCursor(startRow, startCol);
    printf("╔");
    for (int i = 0; i < width - 2; i++) printf("═");
    printf("╗");
    
    // 侧边框
    for (int i = 1; i < height - 1; i++) {
        moveCursor(startRow + i, startCol);
        printf("║");
        moveCursor(startRow + i, startCol + width - 1);
        printf("║");
    }
    
    // 底部边框
    moveCursor(startRow + height - 1, startCol);
    printf("╚");
    for (int i = 0; i < width - 2; i++) printf("═");
    printf("╝");
    
    printf(RESET);
}

// 绘制游戏界面
void renderGame(GameState* game) {
    clearScreen();
    hideCursor();
    
    // 绘制标题
    moveCursor(1, 1);
    printf(BOLD CYAN "🎮 迷宫游戏 - 彩色终端版 🎮" RESET);
    
    // 绘制迷宫边框
    drawBorder(3, 2, MAZE_WIDTH * 2 + 2, MAZE_HEIGHT + 2, CYAN);
    
    // 绘制迷宫
    for (int i = 0; i < MAZE_HEIGHT; i++) {
        moveCursor(4 + i, 3);
        for (int j = 0; j < MAZE_WIDTH; j++) {
            if (i == game->playerX && j == game->playerY) {
                printf(BOLD BLUE "🔵" RESET);
            } else if (i == game->exitX && j == game->exitY) {
                printf(BOLD RED "🎯" RESET);
            } else if (game->maze[i][j] == WALL) {
                printf(BG_BLACK "  " RESET);
            } else {
                printf("  ");
            }
        }
    }
    
    // 绘制信息面板
    int panelCol = MAZE_WIDTH * 2 + 6;
    
    // 游戏信息
    moveCursor(4, panelCol);
    printf(BOLD YELLOW "📊 游戏信息" RESET);
    
    moveCursor(6, panelCol);
    printf("移动次数: " BOLD GREEN "%d" RESET, game->moveCount);
    
    moveCursor(7, panelCol);
    printf("当前位置: " BOLD BLUE "(%d, %d)" RESET, game->playerY, game->playerX);
    
    moveCursor(8, panelCol);
    printf("目标位置: " BOLD RED "(%d, %d)" RESET, game->exitY, game->exitX);
    
    // 控制说明
    moveCursor(10, panelCol);
    printf(BOLD YELLOW "🎮 控制说明" RESET);
    
    moveCursor(12, panelCol);
    printf("W/↑ - 向上移动");
    moveCursor(13, panelCol);
    printf("S/↓ - 向下移动");
    moveCursor(14, panelCol);
    printf("A/← - 向左移动");
    moveCursor(15, panelCol);
    printf("D/→ - 向右移动");
    moveCursor(16, panelCol);
    printf("R   - 重新开始");
    moveCursor(17, panelCol);
    printf("Q   - 退出游戏");
    
    // 图例
    moveCursor(19, panelCol);
    printf(BOLD YELLOW "🎨 图例说明" RESET);
    
    moveCursor(21, panelCol);
    printf("🔵 - 玩家位置");
    moveCursor(22, panelCol);
    printf("🎯 - 出口位置");
    moveCursor(23, panelCol);
    printf(BG_BLACK "  " RESET " - 墙壁");
    moveCursor(24, panelCol);
    printf("   - 通路");
    
    // 如果游戏胜利
    if (game->gameWon) {
        moveCursor(26, panelCol);
        printf(BOLD BG_GREEN BLACK "🎉 恭喜通关! 🎉" RESET);
        moveCursor(27, panelCol);
        printf(BOLD GREEN "用了 %d 步完成!" RESET, game->moveCount);
        moveCursor(28, panelCol);
        printf("按 R 重新开始");
    }
    
    // 底部提示
    moveCursor(MAZE_HEIGHT + 6, 2);
    printf(BOLD MAGENTA "提示: 找到从蓝色圆点到红色目标的路径!" RESET);
    
    fflush(stdout);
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
bool handleInput(GameState* game) {
    char c = getchar();
    
    switch (c) {
        case 'q':
        case 'Q':
        case 27: // ESC
            return false;
        case 'r':
        case 'R':
            restartGame(game);
            break;
        case 'w':
        case 'W':
            if (!game->gameWon) movePlayer(game, -1, 0);
            break;
        case 's':
        case 'S':
            if (!game->gameWon) movePlayer(game, 1, 0);
            break;
        case 'a':
        case 'A':
            if (!game->gameWon) movePlayer(game, 0, -1);
            break;
        case 'd':
        case 'D':
            if (!game->gameWon) movePlayer(game, 0, 1);
            break;
    }
    
    return true;
}

int main() {
    srand(time(NULL));
    
    GameState game = {0};
    
    // 设置终端
    enableRawMode(&game);
    
    // 初始化游戏
    restartGame(&game);
    
    printf(BOLD GREEN "欢迎来到彩色终端迷宫游戏!" RESET "\n");
    printf("按任意键开始...\n");
    getchar();
    
    bool running = true;
    
    while (running) {
        renderGame(&game);
        running = handleInput(&game);
    }
    
    // 恢复终端设置
    clearScreen();
    showCursor();
    disableRawMode(&game);
    
    printf(BOLD CYAN "感谢游玩迷宫游戏!" RESET "\n");
    
    return 0;
}