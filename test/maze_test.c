

/* 随机生成一份迷宫地图 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "../inc/maze.h"

//迷宫数组初始化，墙壁为0，通道为1。初始状态下，除开始为1，其余都为0。
static int maze[MAZE_SIZE][MAZE_SIZE] = {
     [1][1] = 1
};

//开路的eater结构体和指向它的指针，修改迷宫本体使用maze[][]
typedef struct eater{
     int x;
     int y;
}Eater;

Eater eater = {1, 1};
Eater *ptr = &eater; 

//把每次2步的末端指针坐标入栈，用来回溯
Eater stack[MAZE_CELLS];
int top = -1;



//////*各个函数功能*//////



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

//“吞噬墙壁”的函数，负责修改对应方向上2格方块
void eat_wall(Eater *ptr){
     int direction = get_direction(eater.x, eater.y);

     switch(direction){
          case 1:
               stack[++top] = *ptr;
               for(int i=0; i<2; i++){
                    ptr -> y--;
                    maze[ptr->x][ptr->y] = 1;
               }
               break;

          case 2:
               stack[++top] = *ptr;
               for(int i=0; i<2; i++){
                    ptr -> x--;
                    maze[ptr->x][ptr->y] = 1;
               }
               break;

          case 3:
               stack[++top] = *ptr;
               for(int i=0; i<2; i++){
                    ptr -> y++;
                    maze[ptr->x][ptr->y] = 1;
               }
               break;

          case 4:
               stack[++top] = *ptr;
               for(int i=0; i<2; i++){
                    ptr -> x++;  
                    maze[ptr->x][ptr->y] = 1;
               }
               break;

          case 0 ://如果是死胡同，就需要回溯！出栈并用历史坐标赋值
               *ptr = stack[top--];//case0没有入栈 栈顶就是历史 因此使用后缀表达式
     }
}


int main(){
         srand((unsigned int)time(NULL));  

         while(eater.x!= DESTINATION_X || eater.y != DESTINATION_Y){
               eat_wall(ptr);
          }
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