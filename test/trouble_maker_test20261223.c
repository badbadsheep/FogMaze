/* 随机生成一份迷宫地图 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "../inc/maze.h"

#define TROUBLE_MAKE_PCT 3 //打通墙壁の百分之概率

//迷宫数组初始化，墙壁为0，通道为1。初始状态下，除开始为1，其余都为0。
static int maze[MAZE_SIZE][MAZE_SIZE] = {
     [1][1] = 1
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

//随机给出一个可以走的方向和当前坐标，1234上左下右（注意eater是遇到墙0才走）
int get_direction(int x, int y){
     int num=0;
     int option[4] = {-1, -1, -1, -1}; //储存可能的方向 回溯遇到-1跳过即可 (不能初始化为0，不然以为是死胡同就放弃检查下一个)
          
     //先判断是否为墙壁，再判断2格后是否可以走（防止数组越界访问）
     for (int i=1; i<=4; i++){
          switch (i){
               case 1: //向上
                    if((y-1 != 0) && maze[x][y-2] == 0){
                         option[num++] = 1;
                    }
                    break;

               case 2: //向左
                    if((x-1 != 0) && maze[x-2][y] == 0){
                         option[num++] = 2;
                    }
                    break;

               case 3: //向下
                    if((y+1 != MAZE_SIZE-1) && maze[x][y+2] == 0){
                         option[num++] = 3;
                    }
                    break;

               case 4: //向右
                    if((x+1 != MAZE_SIZE-1) && maze[x+2][y] == 0){
                         option[num++] = 4;
                    }
                    break;
          }
     }
     if (num == 0) return 0;
     
     //打乱顺序，给出第一个
     shuffle(option, num);
     return option[0];

}  

//递归迷宫吞噬函数。运行一次时，吞噬对应方向上2格墙壁
void dfs_eat_maze(int x, int y){
    int direction;
    while((direction = get_direction(x, y) )!= 0){ //赋值优先级低于比较
        int new_x=x, new_y=y; //计算新坐标

        switch(direction){
            case 1:
                for(int i=0; i<2; i++){
                    maze[new_x][--new_y] = 1; 

            }
            break;

            case 2:
                for(int i=0; i<2; i++){
                    maze[--new_x][new_y] = 1;
                }
                break;

            case 3:
                for(int i=0; i<2; i++){
                    maze[new_x][++new_y] = 1;
                }
                break;

            case 4:
                for(int i=0; i<2; i++){ 
                    maze[++new_x][new_y] = 1;
                }
                break;
        }
        dfs_eat_maze(new_x, new_y);//循环递归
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
     for (int i=1; i < MAZE_SIZE-2; i++){
          for (int j=1; j < MAZE_SIZE-2; j++){
               if(maze[i][j] == 0 && trouble_make_p()){
                    maze[i][j] = 1;
               }
          }
     }
}

//真正的迷宫生成函数，返回迷宫的首地址，使其他模块可直接使用maze[i][j]来访问迷宫
Define_Maze maze_data(void){ 
     dfs_eat_maze(PLAYER_START_X, PLAYER_START_Y);
     trouble_maker();
     return maze; 
}

int main(){
         
    srand((unsigned int)time(NULL));  
Define_Maze maze = maze_data();
    
         for (int i=0; i<MAZE_SIZE; i++){
               for (int j=0; j<MAZE_SIZE; j++){
                    if (maze[i][j] == 0) {
                         printf("██");
                    }else {
                         printf("  ");
                    }
               }
          printf("\n");
          }
}