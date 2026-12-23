#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "../inc/maze.h"
#define TROUBLE_MAKE_PCT 10


//随机打通墙壁的概率
int trouble_make_p (void){
     int p = rand() % 100;  // 0到99的随机数
     if ( p < TROUBLE_MAKE_PCT ) return 1;
     return 0;
}

void shuffle(int a[], int num){ //只对前num个数字进行重新排列
     int temp;
     for (int i=0; i < num-1; i++){ //洗num-1次
          int which = rand() % (num - i) ;
          
          temp = a[which];
          a[which] = a[num - i - 1];
          a[num - i - 1] = temp;         
     
        }
}
int main(){
    srand((unsigned int)time(NULL));  

    int a[10] = {1,2,3,4,5};
    shuffle(a,4);
    
    for(int i=0; i<10; i++){
        printf("%d",a[i]);
    }

    int b[100] = {0};
    
    for(int i=0; i<99; i++) {
        if(trouble_make_p()) {
            b[i] = 1; 
        }
        printf("%d",b[i]);
    }
}