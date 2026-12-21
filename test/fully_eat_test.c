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
     int flag;//未探索时为0，一旦被探索就变成1
     int direc_top;
     int direc_option[4];
}Eater;

Eater eater = {
    PLAYER_START_X, 
    PLAYER_START_Y, 
    -1,
    0,
    {0}
};
static Eater *ptr = &eater;//用指针来访问修改结构体的值

//把每次2步的末端坐标的结构体入栈，用来回溯
Eater stack[MAZE_CELLS];
int stack_top = -1;



//////*各个函数功能*//////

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

//随机化储存所有可以走的方向和当前坐标，1234上左下右（注意eater是遇到墙0才走）
void store_direc_and_pos(int x, int y){
     int num=0;
     int temp_array[4] = {-1, -1, -1, -1}; //临时按顺序储存可能的方向 回溯遇到-1跳过即可 (不能初始化为0，不然以为是死胡同就放弃检查下一个)
          
     //先判断是否为墙壁，再判断2格后是否可以走（防止数组越界访问）
     for (int i=1; i<=4; i++){
          switch (i){
               case 1: //向上
                    if((y-1 != 0) && maze[x][y-2] == 0){
                         temp_array[num++] = 1;
                    }
                    break;

               case 2: //向左
                    if((x-1 != 0) && maze[x-2][y] == 0){
                         temp_array[num++] = 2;
                    }
                    break;

               case 3: //向下
                    if((y+1 != MAZE_SIZE-1) && maze[x][y+2] == 0){
                         temp_array[num++] = 3;
                    }
                    break;

               case 4: //向右
                    if((x+1 != MAZE_SIZE-1) && maze[x+2][y] == 0){
                         temp_array[num++] = 4;
                    }
                    break;
          }
     }
     if (num == 0) temp_array[num++] = 0;
     
     //打乱顺序，储存方向到direc_option数组，同时移动栈顶
     shuffle(temp_array, num);
     for(int i=0; i<num; i++){
          ptr->direc_option[++ptr->direc_top] = temp_array[i];
     }
     
     //储存坐标(把整个结构体存进去)
     stack[++stack_top] = *ptr;
}  

//选择方向函数。从direc_option任选一个的同时，也负责direc的出栈
int choose_direction(void){
     int direction = ptr->direc_option[ptr->direc_top--];
     return direction;
}

//迷宫吞噬函数。运行一次时，吞噬对应方向上2格墙壁并同步修改eater坐标
void eat_maze(void){
    int direction = choose_direction();

    //单次修改flag
    if (eater.flag == 0) ptr -> flag++;
    switch(direction){
          case 1:
               for(int i=0; i<2; i++){
               ptr -> y--;
               maze[ptr->x][ptr->y] = 1;
          }
          break;

          case 2:
               for(int i=0; i<2; i++){
                    ptr -> x--;
                    maze[ptr->x][ptr->y] = 1;
               }
               break;

          case 3:
               for(int i=0; i<2; i++){
                    ptr -> y++;
                    maze[ptr->x][ptr->y] = 1;
               }
               break;

          case 4:
               for(int i=0; i<2; i++){
                    ptr -> x++;  
                    maze[ptr->x][ptr->y] = 1;
               }
               break;

          case 0 ://如果是死胡同，就需要回溯！
               if (ptr -> direc_top == 0){ //若option已经空栈，则已经没有任何选择，需要返回到上一个节点
                    *ptr = stack[--stack_top]; //当前死路已经入栈，要抛弃，所以要用--前缀来取值赋值
               }
          ptr -> direc_top--;//换一个选择走，即出栈
     }
}

//真正的迷宫生成函数，返回迷宫的首地址，使其他模块可直接使用maze[i][j]来访问迷宫
Define_Maze maze_data(void){ 
    
    store_direc_and_pos(eater.x, eater.y);
    
    while(stack_top != -1){        
        eat_maze();

        if ((eater.direc_top == -1)){
            store_direc_and_pos(eater.x, eater.y);
        }
    }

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