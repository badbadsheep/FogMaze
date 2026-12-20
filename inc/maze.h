#ifndef MAZE_H
#define MAZE_H

//正方形迷宫的边长
#define MAZE_SIZE 31

//所有可能的位置
#define MAZE_CELLS (((MAZE_SIZE - 1) / 2) * ((MAZE_SIZE - 1) / 2))

//玩家起点的坐标
#define PLAYER_START_X 1
#define PLAYER_START_Y 1

//迷宫为墙还是路
#define ISWALL 0
#define ISROAD 1

//终点坐标
#define DESTINATION_X 29
#define DESTINATION_Y 29

//用来获得迷宫数据的函数，返回值是指向首元素的指针
const int (*maze_data(void))[MAZE_SIZE];

//自定义Define_Maze，变量类型为int(*)[MAZE_SIZE]（指向迷宫首行的指针）
typedef const int (*Define_Maze)[MAZE_SIZE];
//这样其他模块只需要写 Define_Maze maze = maze_data(); 即可获得迷宫信息

//int maze_is_wall( *maze, int x, int y);

#endif

