/* 随机生成一份迷宫地图 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "../inc/maze.h"

#define TROUBLE_MAKE_PCT 3 //打通墙壁の百分之概率

//迷宫数组初始化，墙壁为0，通道为1。初始状态下，除开始为1，其余都为0。
static int maze[MAZE_SIZE][MAZE_SIZE] = {
     [PLAYER_START_X][PLAYER_START_Y] = 1
};

//引入表示坐标变化量的二维数组
int pos[2][4] = {
     {0, -1, 0, 1},
     {-1, 0, 1, 0}
};

//洗牌函数（费雪-耶茨洗牌算法：随机挑一个，和倒数第1 2 3...个互换位置）
void shuffle(int a[], int num){ //只对前num个数字进行重新排列
     int temp;
     for (int i=0; i < num-1; i++){ //洗num-1次
          int which = rand() % (num - i) ;
          
          temp = a[which];
          a[which] = a[num - i - 1];
          a[num - i - 1] = temp;         
     }
}

//随机给出一个可以走的方向和当前坐标，0123上左下右（注意eater是遇到墙0才走）
int get_direction(int x, int y){
     int num=0;
     int option[4] = {-1, -1, -1, -1}; //储存可能的方向 回溯遇到-1跳过即可
          
     //先判断是否为墙壁，再判断2格后是否可以走
     for (int i=0; i<4; i++){ //遍历四个方向
          int dx = pos[0][i];
          int dy = pos[1][i];
          
          if ( x + 2*dx <= 0 || 
               y + 2*dy <= 0 ||
               x + 2*dx >= MAZE_SIZE-1 ||
               y + 2*dy >= MAZE_SIZE-1) continue;

          if (maze[x+2*dx][y+2*dy] == 0) {
               option[num] = i;
               num++;
          }
     }//最后得到形如 2 0 -1 -1的数组
   
     if (num == 0) return -1;
     
     //打乱顺序，给出第一个
     shuffle(option, num);
     return option[0];

}  

//递归迷宫吞噬函数。运行一次时，吞噬对应方向上2格墙壁
void dfs_eat_maze(int x, int y){
    int direction;

    while ((direction = get_direction(x, y)) != -1) {
        int dx = pos[0][direction];
        int dy = pos[1][direction];

        maze[x + dx][y + dy] = 1; //先吃1格

        int new_x = x + 2 * dx;   //变换坐标
        int new_y = y + 2 * dy;

        maze[new_x][new_y] = 1;   //再吃当前格

        dfs_eat_maze(new_x, new_y);
    }
}

//随机打通墙壁的概率
int trouble_make_p (void){
     int p = rand() % 100;  // 0到99的随机数
     if ( p < TROUBLE_MAKE_PCT ) return 1;
     return 0;
}

// 随机打通部分墙壁来增加难度
void trouble_maker(void){
     //遍历场上所有点位（除墙壁）
     for (int i=1; i<MAZE_SIZE-1; i++){
          for(int j=1; j<MAZE_SIZE-1; j++){
               if(  
                    (((i+j)&1) != 0 ) && //横纵坐标都为奇，即下标都为偶数时，就不打通
                    maze[i][j] == 0  && 
                    trouble_make_p()
               ) maze[i][j] = 1;
          }
     }
     
}

//迷宫初始化
void maze_refresh(void){
     for(int i=0; i<MAZE_SIZE; i++){
          for(int j=0; j<MAZE_SIZE; j++){
               maze[i][j] = 0;
          }
     }
     maze[PLAYER_START_X][PLAYER_START_Y] = 1;
}
//真正的迷宫生成函数，返回迷宫的首地址，使其他模块可直接使用maze[i][j]来访问迷宫
Define_Maze maze_data(void){ 
     maze_refresh();
     dfs_eat_maze(PLAYER_START_X, PLAYER_START_Y);
     trouble_maker();
     return maze; 
}

























//小彩蛋。帅气的标题：
void print_logo(void)
{
    printf("\n");

    printf("███████╗ ██████╗  ██████╗ ███╗   ███╗ █████╗ ███████╗███████╗\n");
    printf("██╔════╝██╔═══██╗██╔════╝ ████╗ ████║██╔══██╗╚══███╔╝██╔════╝\n");
    printf("█████╗  ██║   ██║██║  ███╗██╔████╔██║███████║  ███╔╝ █████╗\n");
    printf("██╔══╝  ██║   ██║██║   ██║██║╚██╔╝██║██╔══██║ ███╔╝  ██╔══╝\n");
    printf("██║     ╚██████╔╝╚██████╔╝██║ ╚═╝ ██║██║  ██║███████╗███████╗\n");
    printf("╚═╝      ╚═════╝  ╚═════╝ ╚═╝     ╚═╝╚═╝  ╚═╝╚══════╝╚══════╝\n");

    printf("\n");
    printf("   2026.12.24  |  by 高一杨 游昊天 蒋星宇  |  使用WASD移动\n");
    printf("\n");
}