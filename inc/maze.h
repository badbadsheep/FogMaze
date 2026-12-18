#ifndef MAZE_H
#define MAZE_H

//正方形迷宫的边长
#define MAZE_SIZE 31

//玩家起点的坐标
#define PLAYER_START_X 1
#define PLAYER_START_Y 1

//迷宫为墙还是路
#define ISWALL 0
#define ISROAD 1

//终点坐标
#define DESTINATION_Y 29
#define DESTINATION_Y 29

//生成迷宫的函数
??? maze_generate(/*输入什么类型 我再仔细想想*/)
int maze_is_wall(Maze *maze, int x, int y);

#endif

