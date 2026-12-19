/* 随机生成一份迷宫地图 */

#include <stdio.h>
#include "../inc/maze.h"

//迷宫数组初始化，墙壁为0，通道为1。初始状态全为0
static int maze[MAZE_SIZE][MAZE_SIZE] = {0};

//迷宫生成函数，直接修改maze
void maze_generate(void){

}

//迷宫调用函数，返回迷宫的首地址，使其他模块可直接使用maze[i][j]来访问迷宫
Define_Maze maze_data(void){ 
     return maze; //其实可以与迷宫生成函数合并 但单独出来可适当增加可读性
}

