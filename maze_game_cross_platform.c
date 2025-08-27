#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#ifdef _WIN32
    #include <conio.h>
    #define CLEAR_SCREEN "cls"
#else
    #include <termios.h>
    #include <unistd.h>
    #define CLEAR_SCREEN "clear"
    
    // Linux/Mac下的getch实现
    int getch() {
        struct termios oldt, newt;
        int ch;
        tcgetattr(STDIN_FILENO, &oldt);
        newt = oldt;
        newt.c_lflag &= ~(ICANON | ECHO);
        tcsetattr(STDIN_FILENO, TCSANOW, &newt);
        ch = getchar();
        tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
        return ch;
    }
#endif

#define WIDTH 21
#define HEIGHT 21
#define WALL '#'
#define PATH ' '
#define PLAYER 'P'
#define EXIT 'E'

// 迷宫结构
char maze[HEIGHT][WIDTH];
int playerX = 1, playerY = 1;
int exitX = WIDTH-2, exitY = HEIGHT-2;

// 方向数组：上、右、下、左
int dx[] = {-1, 0, 1, 0};
int dy[] = {0, 1, 0, -1};

// 初始化迷宫（全部设为墙）
void initMaze() {
    for(int i = 0; i < HEIGHT; i++) {
        for(int j = 0; j < WIDTH; j++) {
            maze[i][j] = WALL;
        }
    }
}

// 检查坐标是否有效
int isValid(int x, int y) {
    return x >= 0 && x < HEIGHT && y >= 0 && y < WIDTH;
}

// 使用递归回溯算法生成迷宫
void generateMaze(int x, int y) {
    maze[x][y] = PATH;
    
    // 随机打乱方向
    int dirs[] = {0, 1, 2, 3};
    for(int i = 0; i < 4; i++) {
        int j = rand() % 4;
        int temp = dirs[i];
        dirs[i] = dirs[j];
        dirs[j] = temp;
    }
    
    // 尝试四个方向
    for(int i = 0; i < 4; i++) {
        int nx = x + dx[dirs[i]] * 2;
        int ny = y + dy[dirs[i]] * 2;
        
        if(isValid(nx, ny) && maze[nx][ny] == WALL) {
            maze[x + dx[dirs[i]]][y + dy[dirs[i]]] = PATH;
            generateMaze(nx, ny);
        }
    }
}

// 显示迷宫
void displayMaze() {
    system(CLEAR_SCREEN);
    
    printf("=== 迷宫游戏 ===\n");
    printf("使用WASD移动，找到出口(E)!\n");
    printf("当前位置: (%d, %d)\n", playerY, playerX);
    printf("目标位置: (%d, %d)\n\n", exitY, exitX);
    
    for(int i = 0; i < HEIGHT; i++) {
        for(int j = 0; j < WIDTH; j++) {
            if(i == playerX && j == playerY) {
                printf("%c", PLAYER);
            } else if(i == exitX && j == exitY) {
                printf("%c", EXIT);
            } else {
                printf("%c", maze[i][j]);
            }
        }
        printf("\n");
    }
    
    printf("\n控制说明:\n");
    printf("W - 向上移动\n");
    printf("S - 向下移动\n");
    printf("A - 向左移动\n");
    printf("D - 向右移动\n");
    printf("Q - 退出游戏\n");
}

// 移动玩家
int movePlayer(char direction) {
    int newX = playerX, newY = playerY;
    
    switch(direction) {
        case 'w': case 'W': newX--; break;
        case 's': case 'S': newX++; break;
        case 'a': case 'A': newY--; break;
        case 'd': case 'D': newY++; break;
        default: return 0;
    }
    
    // 检查新位置是否有效且不是墙
    if(isValid(newX, newY) && maze[newX][newY] != WALL) {
        playerX = newX;
        playerY = newY;
        return 1;
    }
    
    return 0;
}

// 检查是否到达出口
int checkWin() {
    return (playerX == exitX && playerY == exitY);
}

// 显示游戏开始界面
void showStartScreen() {
    system(CLEAR_SCREEN);
    printf("╔══════════════════════════════════╗\n");
    printf("║          迷宫游戏 v1.0           ║\n");
    printf("╠══════════════════════════════════╣\n");
    printf("║  游戏目标：从起点(P)到达出口(E)  ║\n");
    printf("║                                  ║\n");
    printf("║  控制方式：                      ║\n");
    printf("║    W - 向上移动                  ║\n");
    printf("║    S - 向下移动                  ║\n");
    printf("║    A - 向左移动                  ║\n");
    printf("║    D - 向右移动                  ║\n");
    printf("║    Q - 退出游戏                  ║\n");
    printf("║                                  ║\n");
    printf("║  符号说明：                      ║\n");
    printf("║    # - 墙壁                      ║\n");
    printf("║      - 通路                      ║\n");
    printf("║    P - 玩家位置                  ║\n");
    printf("║    E - 出口                      ║\n");
    printf("╚══════════════════════════════════╝\n");
    printf("\n按任意键开始游戏...\n");
}

int main() {
    srand(time(NULL));
    
    showStartScreen();
    getch();
    
    // 初始化并生成迷宫
    initMaze();
    generateMaze(1, 1);
    
    // 确保起点和终点是通路
    maze[1][1] = PATH;
    maze[exitX][exitY] = PATH;
    
    char input;
    int moveCount = 0;
    
    while(1) {
        displayMaze();
        
        if(checkWin()) {
            printf("\n🎉 恭喜你！成功找到出口！🎉\n");
            printf("总共移动了 %d 步\n", moveCount);
            printf("按任意键退出...\n");
            getch();
            break;
        }
        
        printf("\n请输入移动方向: ");
        input = getch();
        printf("%c\n", input);  // 显示用户输入
        
        if(input == 'q' || input == 'Q') {
            printf("\n游戏结束！感谢游玩！\n");
            break;
        }
        
        if(movePlayer(input)) {
            moveCount++;
        } else {
            printf("无法移动到那里！请尝试其他方向。\n");
            printf("按任意键继续...\n");
            getch();
        }
    }
    
    return 0;
}