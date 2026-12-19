#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "../inc/maze.h"

static int maze[MAZE_SIZE][MAZE_SIZE] = {0};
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


    
int main(){
    srand((unsigned int)time(NULL)); 
    int x=0, y=0;
    scanf("%d %d",&x,&y);
for(int i=0; i<10; i++){
    int a = get_direction(x,y);
    printf("%d",a);
}
}