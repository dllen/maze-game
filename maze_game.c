#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <conio.h>  // Windows系统使用，Linux/Mac请使用termios.h

#define WIDTH 21
#define HEIGHT 21
#define WALL '#'
#define PATH ' '
#define PLAYER 'P'
#define EXIT 'E'
#define VISITED 'V'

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
    system("clear");  // Linux/Mac使用clear，Windows使用cls
    
    printf("迷宫游戏 - 使用WASD移动，找到出口(E)!\n");
    printf("当前位置: (%d, %d)\n\n", playerX, playerY);
    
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

int main() {
    srand(time(NULL));
    
    printf("欢迎来到迷宫游戏!\n");
    printf("按任意键开始游戏...\n");
    getch();
    
    // 初始化并生成迷宫
    initMaze();
    generateMaze(1, 1);
    
    // 确保起点和终点是通路
    maze[1][1] = PATH;
    maze[exitX][exitY] = PATH;
    
    char input;
    while(1) {
        displayMaze();
        
        if(checkWin()) {
            printf("\n恭喜你！成功找到出口！\n");
            printf("按任意键退出...\n");
            getch();
            break;
        }
        
        printf("\n使用WASD移动 (q退出): ");
        input = getch();
        
        if(input == 'q' || input == 'Q') {
            printf("\n游戏结束！\n");
            break;
        }
        
        if(!movePlayer(input)) {
            printf("\n无法移动到那里！\n");
        }
    }
    
    return 0;
}