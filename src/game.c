#include "../inc/game.h"
#include <conio.h>    // _kbhit / _getch
#include <time.h>     // time / difftime

static time_t g_start_time;   // 开局时刻

//玩家初始的位置
void game_init_player(playerPosition *p)
{
    p->x = PLAYER_START_X;
    p->y = PLAYER_START_Y; 
}

//检测玩家的运动行为，wsad，也就是移动方向
int game_read_direction(int *dx, int *dy)
{
    if(!_kbhit())
    {
        return 0;
    }
    int ch=_getch();
    if(ch=='w')
    {
        *dx=0;
        *dy=-1;
    }
    else if(ch=='s')
    {
        *dx=0;
        *dy=1;
    }
    else if(ch=='a')
    {
        *dx=-1;
        *dy=0;
    }
    else if(ch=='d')
    {
        *dx=1;
        *dy=0;
    }
    else 
    {
        return 0;
    }
    return 1;
    
}
//移动玩家位置，检测是否会撞到墙壁；用0/1表示成功与否，若成功则更新坐标
int game_try_move(playerPosition *p, Define_Maze maze, int dx, int dy)
{
    int nx=p->x+dx;
    int ny=p->y+dy;
    if(nx<0||ny<0||nx>=MAZE_SIZE||ny>=MAZE_SIZE)
    {
        return 0;
    }
    if(maze[nx][ny]==ISWALL)
    {
        return 0;
    }
    p->x=nx;
    p->y=ny;
    return 1;

}

// 判断是否到达终点，用返回值1/0表示
int game_is_win(const playerPosition *p)
{
    return p->x == DESTINATION_X && p->y == DESTINATION_Y;
}

//开始计时
void game_timer_start(void)
{
    g_start_time=time(NULL);  
}

//计算时间间隔
double game_timer_elapsed(void)
{
    return difftime(time(NULL), g_start_time);
}
