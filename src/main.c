
#include "../inc/game.h"
#include "../inc/maze.h"
#include "../inc/render.h"

#include <stdio.h>
#include <windows.h>
#include <time.h>
#include <conio.h>
#include <stdlib.h>

int main(void)
{
    /* 前置工作 */
    srand((unsigned int)time(NULL));
    SetConsoleOutputCP(CP_UTF8);
    caps_lock_on();
       
    // 震撼开场
    print_logo();
    printf("\n按任意键开始游戏...");
    _getch();

    /* 外层循环：控制重新开始 */
    while (1)
    {
        // 生成新迷宫
        Define_Maze maze = maze_data();

        // 初始化玩家
        playerPosition player;
        game_init_player(&player);

        // 开始计时
        game_timer_start();

        // 初始化渲染
        render_init();


        /* 每一局循环：当前一局的游戏过程 */
        while (1)
        {
            int dx = 0;
            int dy = 0;

            // 读取输入并尝试移动
            if (game_read_direction(&dx, &dy))
            {
                game_try_move(&player, maze, dx, dy);
            }

            // 绘制当前画面
            render_draw(maze, &player, game_timer_elapsed());

            // 判断是否通关
            if (game_is_win(&player))
            {
                break;
            }

            Sleep(30);
        }

        /* 当前一局结束 */
        render_restore();

        printf("\n你太牛了！用 %.1f 秒就通关了！\n",
               game_timer_elapsed());

        printf("\n按 N 重新开始");
        printf("\n按 M 退出游戏\n");

        /* 内层循环：等待玩家选择 */
        while (1)
        {
            int ch = _getch();

            if (ch == 'n' || ch == 'N')
            {
                break;
            }

            if (ch == 'm' || ch == 'M')
            {
                return 0;
            }
        }
    }

    return 0;
}
