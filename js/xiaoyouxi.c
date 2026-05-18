#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <conio.h>
#include <windows.h>

#define WIDTH 21  // 迷宫宽度（奇数）
#define HEIGHT 15 // 迷宫高度（奇数）
#define WALL 1
#define PATH 0
#define PLAYER 2
#define EXIT 3
#define COIN 4

// 迷宫地图
int maze[HEIGHT][WIDTH];
int playerX, playerY;  // 玩家位置
int exitX, exitY;      // 出口位置
int score = 0;         // 玩家得分
int totalCoins = 0;    // 总分数点数
int coinsCollected = 0; // 已收集分数点

// 方向数组：上、下、左、右
int dx[] = {0, 0, -1, 1};
int dy[] = {-1, 1, 0, 0};

// 初始化迷宫（全部设为墙）
void initMaze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            maze[i][j] = WALL;
        }
    }
}

// 检查坐标是否有效
int isValid(int x, int y) {
    return x > 0 && x < WIDTH - 1 && y > 0 && y < HEIGHT - 1;
}

// 使用递归回溯算法生成迷宫
void generateMaze(int x, int y) {
    maze[y][x] = PATH;
    
    // 随机打乱方向顺序
    int dirs[] = {0, 1, 2, 3};
    for (int i = 3; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = dirs[i];
        dirs[i] = dirs[j];
        dirs[j] = temp;
    }
    
    // 尝试四个方向
    for (int i = 0; i < 4; i++) {
        int nx = x + dx[dirs[i]] * 2;
        int ny = y + dy[dirs[i]] * 2;
        
        if (isValid(nx, ny) && maze[ny][nx] == WALL) {
            // 打通中间的墙
            maze[y + dy[dirs[i]]][x + dx[dirs[i]]] = PATH;
            generateMaze(nx, ny);
        }
    }
}

// 在路径上随机生成分数点
void generateCoins() {
    totalCoins = 0;
    for (int i = 1; i < HEIGHT - 1; i++) {
        for (int j = 1; j < WIDTH - 1; j++) {
            // 每隔一定距离在路径上生成分数点
            if (maze[i][j] == PATH && (i + j) % 4 == 0) {
                // 避免在起点和出口附近生成
                if (abs(i - playerY) + abs(j - playerX) > 3 &&
                    abs(i - exitY) + abs(j - exitX) > 3) {
                    maze[i][j] = COIN;
                    totalCoins++;
                }
            }
        }
    }
}

// 设置出口（选择最远的点）
void setExit() {
    // 简单策略：选择右下角附近的可用位置
    for (int i = HEIGHT - 2; i > 0; i--) {
        for (int j = WIDTH - 2; j > 0; j--) {
            if (maze[i][j] == PATH) {
                exitX = j;
                exitY = i;
                maze[i][j] = EXIT;
                return;
            }
        }
    }
}

// 放置玩家
void setPlayer() {
    playerX = 1;
    playerY = 1;
    // 确保起点是路径
    if (maze[playerY][playerX] == WALL) {
        maze[playerY][playerX] = PATH;
    }
}

// 显示迷宫
void displayMaze() {
    system("cls");  // 清屏
    
    printf("=== 迷宫游戏 ===\n");
    printf("使用方向键控制移动，收集金币(C)，到达出口(E)\n");
    printf("当前得分: %d/%d (金币: %d/%d)\n\n", score, totalCoins * 10, coinsCollected, totalCoins);
    
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == playerY && j == playerX) {
                printf("P ");  // 玩家
            } else {
                switch (maze[i][j]) {
                    case WALL:  printf("█ "); break;
                    case PATH:  printf("  "); break;
                    case EXIT:  printf("E "); break;
                    case COIN:  printf("C "); break;
                    default:    printf("  "); break;
                }
            }
        }
        printf("\n");
    }
    
    printf("\n操作: ↑↓←→ 移动 | Q 退出\n");
}

// 移动玩家
int movePlayer(int direction) {
    int newX = playerX + dx[direction];
    int newY = playerY + dy[direction];
    
    // 检查边界和墙
    if (newX < 0 || newX >= WIDTH || newY < 0 || newY >= HEIGHT) {
        return 0;
    }
    if (maze[newY][newX] == WALL) {
        return 0;
    }
    
    // 移动玩家
    playerX = newX;
    playerY = newY;
    
    // 检查是否收集到金币
    if (maze[newY][newX] == COIN) {
        int coinValue = rand() % 10 + 1;  // 随机1-10分
        score += coinValue;
        coinsCollected++;
        maze[newY][newX] = PATH;  // 收集后变为普通路径
        printf("\n获得 %d 分！\n", coinValue);
        Sleep(300);
    }
    
    // 检查是否到达出口
    if (newX == exitX && newY == exitY) {
        return 2;  // 到达出口
    }
    
    return 1;  // 正常移动
}

// 游戏结束判断
void gameOver() {
    int halfTotal = (totalCoins * 10) / 2;
    
    printf("\n========================================\n");
    printf("游戏结束！\n");
    printf("最终得分: %d\n", score);
    printf("总分的一半: %d\n", halfTotal);
    printf("收集金币: %d/%d\n", coinsCollected, totalCoins);
    
    // 胜利条件：得分少于总分的一半
    if (score < halfTotal) {
        printf("\n*** 恭喜！你赢了！ ***\n");
        printf("你的得分 %d 少于总分的一半 %d\n", score, halfTotal);
    } else {
        printf("\n*** 游戏失败！ ***\n");
        printf("你的得分 %d 大于或等于总分的一半 %d\n", score, halfTotal);
    }
    printf("========================================\n");
}

// 主游戏循环
void gameLoop() {
    int running = 1;
    int result;
    
    while (running) {
        displayMaze();
        
        // 获取键盘输入
        if (_kbhit()) {
            int key = _getch();
            
            // 处理方向键（方向键会发送两个字符：224/0 + 方向码）
            if (key == 224 || key == 0) {
                key = _getch();
                switch (key) {
                    case 72: result = movePlayer(0); break;  // 上
                    case 80: result = movePlayer(1); break;  // 下
                    case 75: result = movePlayer(2); break;  // 左
                    case 77: result = movePlayer(3); break;  // 右
                    default: result = 0; break;
                }
            } else {
                // 普通按键
                switch (key) {
                    case 'w': case 'W': result = movePlayer(0); break;
                    case 's': case 'S': result = movePlayer(1); break;
                    case 'a': case 'A': result = movePlayer(2); break;
                    case 'd': case 'D': result = movePlayer(3); break;
                    case 'q': case 'Q': running = 0; continue;
                    default: result = 0; break;
                }
            }
            
            if (result == 2) {
                // 到达出口
                displayMaze();
                running = 0;
            }
        }
        
        Sleep(50);  // 控制帧率
    }
    
    gameOver();
}

// 初始化新游戏
void newGame() {
    score = 0;
    totalCoins = 0;
    coinsCollected = 0;
    
    initMaze();
    srand(time(NULL));
    
    // 从起点开始生成迷宫
    generateMaze(1, 1);
    
    setPlayer();
    setExit();
    generateCoins();
}

int main() {
    printf("=== 迷宫游戏 ===\n");
    printf("准备开始新游戏...\n");
    Sleep(1000);
    
    newGame();
    gameLoop();
    
    printf("按任意键退出...\n");
    _getch();
    
    return 0;
}