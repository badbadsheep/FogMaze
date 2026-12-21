#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "../inc/maze.h"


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
}