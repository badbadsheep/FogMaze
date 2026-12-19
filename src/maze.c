/* 随机生成一份迷宫地图 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "../inc/maze.h"

//迷宫数组初始化，墙壁为0，通道为1。初始状态全为0
static int maze[MAZE_SIZE][MAZE_SIZE] = {0};

//srand以UTC时间作随机种子，决定整条随机数序列，rand() 负责依次取出序列中的数字。
srand((unsigned int)time(NULL));  



/*各个函数功能*/

//随机给出一个可以走的方向（注意eater是遇到墙才走）
int get_direction(int x, int y){
     
     int direc_option[4];
     int options_num=0, random_result=0;
          //先判断是否为墙壁，再判断2格后是否可以走（防止数组越界访问）
     for (int direc=1, opt=0; direc<=4; direc++){
          switch (direc){
               case 1: //向上
                    if((y-1 != 0) && maze[x][y-2] == 0){
                         direc_option[opt++]= 1;
                         options_num++;
                    }
                    break;
               case 2: //向左
                    if((x-1 != 0) && maze[x-2][y] == 0){
                         direc_option[opt++] = 2;
                         options_num++;
                    }
                    break;
               case 3: //向下
                    if((y+1 != MAZE_SIZE-1) && maze[x][y+2] == 0){
                         direc_option[opt++] = 3;
                         options_num++;
                    }
                    break;
               case 4: //向右
                    if((x+1 != MAZE_SIZE-1) && maze[x+2][y] == 0){
                         direc_option[opt++] = 4;
                         options_num++;
                    }
                    break;    
          }
     }
     if (options_num == 0){
          return 0;
     }
     random_result = direc_option[rand() % options_num];
     return random_result;
}     


//迷宫生成函数，直接修改maze
void maze_generate(void){

//明天写 累死我了


}

//迷宫调用函数，返回迷宫的首地址，使其他模块可直接使用maze[i][j]来访问迷宫
Define_Maze maze_data(void){ 
     return maze; //其实可以与迷宫生成函数合并 但单独出来可适当增加可读性
}

