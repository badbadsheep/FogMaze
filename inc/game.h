#ifndef GAME_H
#define GAME_H

#include "maze.h"

// 玩家坐标
typedef struct play_now_position {
    int x;
    int y;
} playerPosition;

// [TODO-1] 把玩家放到起点
void game_init_player(playerPosition *p);

// [TODO-2] 读一次按键：1 = 有效方向（写入 dx/dy），0 = 没按或不是移动键
int game_read_direction(int *dx, int *dy);

// [TODO-3] 试移动：被挡则返回 0 且坐标不变
int game_try_move(playerPosition *p, Define_Maze maze, int dx, int dy);

// [TODO-4] 是否到达出口
int game_is_win(const playerPosition *p);

// [TODO-5] 记录开局时刻
void game_timer_start(void);

// [TODO-7] 返回已用秒数
double game_timer_elapsed(void);

#endif
