#include "../inc/game.h"
#include "../inc/maze.h"
#include <stdio.h>      // printf
#include <windows.h>    // Sleep

int main(void)
{
    // [TODO-8] 先 maze_generate() 再 maze_data()
    Define_Maze maze = maze_data();

    // [TODO-9] 声明玩家并调用 game_init_player(&player)，注意 &
    playerPosition player;

    // [TODO-10] 调用 game_timer_start()


    // [TODO-11] while(1)：读输入 → 试移动 → printf 顶替绘制 → 胜利则 break → Sleep(30)


    // [TODO-12] printf 打印 game_timer_elapsed()

    return 0;
}
