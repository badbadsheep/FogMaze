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
        *dy=1;
    }
    else if(ch=='s')
    {
        *dx=0;
        *dy=-1;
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

// [TODO-3] 先算 nx/ny → if 越界 return 0 → if 撞墙 return 0 → 通过才更新 p->x/p->y
//          越界检查必须写在撞墙检查前面；查墙写 maze[nx][ny] == ISWALL（x 在前）
int game_try_move(playerPosition *p, Define_Maze maze, int dx, int dy)
{
    (void)p;    // 占位，填完删掉
    (void)maze;
    (void)dx;
    (void)dy;
    return 0;
}

// [TODO-4] return (p->x == DESTINATION_X && p->y == DESTINATION_Y);
int game_is_win(const playerPosition *p)
{
    (void)p;   // 占位，填完删掉
    return 0;
}

// [TODO-5] g_start_time = time(NULL);
void game_timer_start(void)
{
}

// [TODO-7] return difftime(time(NULL), g_start_time);
double game_timer_elapsed(void)
{
    return 0.0;   // 占位，填完删掉
}
