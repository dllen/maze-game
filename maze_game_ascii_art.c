#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>
#include <unistd.h>
#include <termios.h>
#include <string.h>

// ANSI颜色和样式
#define RESET   "\033[0m"
#define BOLD    "\033[1m"
#define DIM     "\033[2m"
#define UNDERLINE "\033[4m"
#define BLINK   "\033[5m"
#define REVERSE "\033[7m"

// 前景色
#define BLACK   "\033[30m"
#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define BLUE    "\033[34m"
#define MAGENTA "\033[35m"
#define CYAN    "\033[36m"
#define WHITE   "\033[37m"

// 背景色
#define BG_BLACK   "\033[40m"
#define BG_RED     "\033[41m"
#define BG_GREEN   "\033[42m"
#define BG_YELLOW  "\033[43m"
#define BG_BLUE    "\033[44m"
#define BG_MAGENTA "\033[45m"
#define BG_CYAN    "\033[46m"
#define BG_WHITE   "\033[47m"

// 亮色
#define BRIGHT_BLACK   "\033[90m"
#define BRIGHT_RED     "\033[91m"
#define BRIGHT_GREEN   "\033[92m"
#define BRIGHT_YELLOW  "\033[93m"
#define BRIGHT_BLUE    "\033[94m"
#define BRIGHT_MAGENTA "\033[95m"
#define BRIGHT_CYAN    "\033[96m"
#define BRIGHT_WHITE   "\033[97m"

// 亮背景色
#define BG_BRIGHT_BLACK   "\033[100m"
#define BG_BRIGHT_RED     "\033[101m"
#define BG_BRIGHT_GREEN   "\033[102m"
#define BG_BRIGHT_YELLOW  "\033[103m"
#define BG_BRIGHT_BLUE    "\033[104m"
#define BG_BRIGHT_MAGENTA "\033[105m"
#define BG_BRIGHT_CYAN    "\033[106m"
#define BG_BRIGHT_WHITE   "\033[107m"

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

// 终端控制函数
void enableRawMode(GameState* game) {
    tcgetattr(STDIN_FILENO, &game->oldTermios);
    struct termios raw = game->oldTermios;
    raw.c_lflag &= ~(ECHO | ICANON);
    raw.c_cc[VMIN] = 1;
    raw.c_cc[VTIME] = 0;
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw);
}

void disableRawMode(GameState* game) {
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &game->oldTermios);
}

void clearScreen() {
    printf("\033[2J\033[H");
    fflush(stdout);
}

void moveCursor(int row, int col) {
    printf("\033[%d;%dH", row, col);
}

void hideCursor() {
    printf("\033[?25l");
    fflush(stdout);
}

void showCursor() {
    printf("\033[?25h");
    fflush(stdout);
}

// 游戏逻辑函数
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

bool isValid(int x, int y) {
    return x >= 0 && x < MAZE_HEIGHT && y >= 0 && y < MAZE_WIDTH;
}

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

// 绘制装饰性边框
void drawBorder(int startRow, int startCol, int width, int height, const char* color, const char* title) {
    printf("%s", color);
    
    // 顶部边框
    moveCursor(startRow, startCol);
    printf("╔");
    if (title && strlen(title) > 0) {
        int titleLen = strlen(title);
        int padding = (width - titleLen - 4) / 2;
        for (int i = 0; i < padding; i++) printf("═");
        printf("[ %s ]", title);
        for (int i = 0; i < width - titleLen - padding - 6; i++) printf("═");
    } else {
        for (int i = 0; i < width - 2; i++) printf("═");
    }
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

// 绘制ASCII艺术标题
void drawTitle() {
    moveCursor(1, 1);
    printf(BOLD BRIGHT_CYAN);
    printf("███╗   ███╗ █████╗ ███████╗███████╗     ██████╗  █████╗ ███╗   ███╗███████╗\n");
    printf("████╗ ████║██╔══██╗╚══███╔╝██╔════╝    ██╔════╝ ██╔══██╗████╗ ████║██╔════╝\n");
    printf("██╔████╔██║███████║  ███╔╝ █████╗      ██║  ███╗███████║██╔████╔██║█████╗  \n");
    printf("██║╚██╔╝██║██╔══██║ ███╔╝  ██╔══╝      ██║   ██║██╔══██║██║╚██╔╝██║██╔══╝  \n");
    printf("██║ ╚═╝ ██║██║  ██║███████╗███████╗    ╚██████╔╝██║  ██║██║ ╚═╝ ██║███████╗\n");
    printf("╚═╝     ╚═╝╚═╝  ╚═╝╚══════╝╚══════╝     ╚═════╝ ╚═╝  ╚═╝╚═╝     ╚═╝╚══════╝\n");
    printf(RESET);
}

// 绘制游戏界面
void renderGame(GameState* game) {
    clearScreen();
    hideCursor();
    
    // 绘制ASCII艺术标题
    drawTitle();
    
    // 绘制迷宫边框
    drawBorder(8, 2, MAZE_WIDTH * 2 + 2, MAZE_HEIGHT + 2, BRIGHT_CYAN, "MAZE");
    
    // 绘制迷宫
    for (int i = 0; i < MAZE_HEIGHT; i++) {
        moveCursor(9 + i, 3);
        for (int j = 0; j < MAZE_WIDTH; j++) {
            if (i == game->playerX && j == game->playerY) {
                if (game->gameWon) {
                    printf(BOLD BRIGHT_GREEN "★★" RESET);
                } else {
                    printf(BOLD BRIGHT_BLUE "●●" RESET);
                }
            } else if (i == game->exitX && j == game->exitY) {
                printf(BOLD BRIGHT_RED "▓▓" RESET);
            } else if (game->maze[i][j] == WALL) {
                printf(BG_BRIGHT_BLACK "  " RESET);
            } else {
                printf(BG_WHITE "  " RESET);
            }
        }
    }
    
    // 信息面板
    int panelCol = MAZE_WIDTH * 2 + 6;
    int panelRow = 8;
    
    // 游戏统计
    drawBorder(panelRow, panelCol, 30, 8, BRIGHT_YELLOW, "STATS");
    moveCursor(panelRow + 2, panelCol + 2);
    printf(BOLD WHITE "Moves: " BRIGHT_GREEN "%d" RESET, game->moveCount);
    moveCursor(panelRow + 3, panelCol + 2);
    printf(BOLD WHITE "Position: " BRIGHT_BLUE "(%d, %d)" RESET, game->playerY, game->playerX);
    moveCursor(panelRow + 4, panelCol + 2);
    printf(BOLD WHITE "Target: " BRIGHT_RED "(%d, %d)" RESET, game->exitY, game->exitX);
    moveCursor(panelRow + 5, panelCol + 2);
    if (game->gameWon) {
        printf(BOLD BRIGHT_GREEN "STATUS: COMPLETED!" RESET);
    } else {
        printf(BOLD WHITE "STATUS: " YELLOW "IN PROGRESS" RESET);
    }
    
    // 控制说明
    panelRow += 9;
    drawBorder(panelRow, panelCol, 30, 10, BRIGHT_MAGENTA, "CONTROLS");
    moveCursor(panelRow + 2, panelCol + 2);
    printf(BOLD WHITE "W/↑" RESET " - Move Up");
    moveCursor(panelRow + 3, panelCol + 2);
    printf(BOLD WHITE "S/↓" RESET " - Move Down");
    moveCursor(panelRow + 4, panelCol + 2);
    printf(BOLD WHITE "A/←" RESET " - Move Left");
    moveCursor(panelRow + 5, panelCol + 2);
    printf(BOLD WHITE "D/→" RESET " - Move Right");
    moveCursor(panelRow + 6, panelCol + 2);
    printf(BOLD WHITE "R" RESET "   - Restart Game");
    moveCursor(panelRow + 7, panelCol + 2);
    printf(BOLD WHITE "Q" RESET "   - Quit Game");
    
    // 图例
    panelRow += 11;
    drawBorder(panelRow, panelCol, 30, 7, BRIGHT_CYAN, "LEGEND");
    moveCursor(panelRow + 2, panelCol + 2);
    printf(BOLD BRIGHT_BLUE "●●" RESET " - Player");
    moveCursor(panelRow + 3, panelCol + 2);
    printf(BOLD BRIGHT_RED "▓▓" RESET " - Exit");
    moveCursor(panelRow + 4, panelCol + 2);
    printf(BG_BRIGHT_BLACK "  " RESET " - Wall");
    moveCursor(panelRow + 5, panelCol + 2);
    printf(BG_WHITE "  " RESET " - Path");
    
    // 胜利信息
    if (game->gameWon) {
        panelRow += 8;
        drawBorder(panelRow, panelCol, 30, 6, BRIGHT_GREEN, "VICTORY");
        moveCursor(panelRow + 2, panelCol + 2);
        printf(BOLD BRIGHT_GREEN "🎉 CONGRATULATIONS! 🎉" RESET);
        moveCursor(panelRow + 3, panelCol + 2);
        printf(BOLD WHITE "Completed in " BRIGHT_YELLOW "%d" WHITE " moves!" RESET, game->moveCount);
        moveCursor(panelRow + 4, panelCol + 2);
        printf(BOLD BRIGHT_CYAN "Press R to play again!" RESET);
    }
    
    // 底部提示
    moveCursor(MAZE_HEIGHT + 12, 2);
    printf(BOLD BRIGHT_MAGENTA "🎯 Find your way from the blue dot to the red target! 🎯" RESET);
    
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

// 显示启动画面
void showStartScreen() {
    clearScreen();
    drawTitle();
    
    moveCursor(8, 1);
    printf(BOLD BRIGHT_WHITE "═══════════════════════════════════════════════════════════════════════════════\n");
    printf("                          🎮 WELCOME TO MAZE GAME! 🎮                         \n");
    printf("═══════════════════════════════════════════════════════════════════════════════\n");
    printf(RESET);
    
    moveCursor(12, 1);
    printf(BOLD YELLOW "🎯 OBJECTIVE:" RESET " Navigate from the blue dot to the red target!\n");
    printf(BOLD YELLOW "🎮 CONTROLS:" RESET " Use WASD or arrow keys to move\n");
    printf(BOLD YELLOW "🔄 RESTART:" RESET " Press R to generate a new maze\n");
    printf(BOLD YELLOW "🚪 EXIT:" RESET " Press Q or ESC to quit\n\n");
    
    printf(BOLD BRIGHT_GREEN "Features:\n" RESET);
    printf("  • Randomly generated mazes using recursive backtracking\n");
    printf("  • Colorful ASCII art interface\n");
    printf("  • Move counter and position tracking\n");
    printf("  • Victory celebration\n");
    printf("  • Instant restart functionality\n\n");
    
    printf(BOLD BRIGHT_CYAN "Press any key to start your adventure..." RESET);
    fflush(stdout);
}

int main() {
    srand(time(NULL));
    
    GameState game = {0};
    
    // 显示启动画面
    showStartScreen();
    getchar();
    
    // 设置终端
    enableRawMode(&game);
    
    // 初始化游戏
    restartGame(&game);
    
    bool running = true;
    
    while (running) {
        renderGame(&game);
        running = handleInput(&game);
    }
    
    // 恢复终端设置
    clearScreen();
    showCursor();
    disableRawMode(&game);
    
    // 结束画面
    printf(BOLD BRIGHT_CYAN);
    printf("╔══════════════════════════════════════╗\n");
    printf("║        Thanks for playing!           ║\n");
    printf("║     🎮 MAZE GAME - ASCII ART 🎮      ║\n");
    printf("║                                      ║\n");
    printf("║   Hope you enjoyed the adventure!    ║\n");
    printf("╚══════════════════════════════════════╝\n");
    printf(RESET);
    
    return 0;
}