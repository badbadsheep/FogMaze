#include "../inc/game.h"
#include <conio.h>    // _kbhit / _getch
#include <time.h>     // clock / CLOCKS_PER_SEC

static clock_t g_start_time;   // 开局时刻

// [TODO-1] 两条赋值，用 PLAYER_START_X / PLAYER_START_Y；p 是指针，写 p->x
void game_init_player(playerPosition *p)
{
    (void)p;   // 占位，填完删掉
}

// [TODO-2] 1 个 if（_kbhit 探测，没键 return 0）+ 1 组 if/else if（w a s d，大小写都认）
int game_read_direction(int *dx, int *dy)
{
    (void)dx;  // 占位，填完删掉
    (void)dy;
    return 0;
}

// [TODO-3] 先算 nx/ny → if 越界 return 0 → if 撞墙 return 0 → 通过才更新 p->x/p->y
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

// [TODO-5] g_start_time = clock();
void game_timer_start(void)
{
}

// [TODO-7] return (double)(clock() - g_start_time) / CLOCKS_PER_SEC;
double game_timer_elapsed(void)
{
    return 0.0;   // 占位，填完删掉
}
