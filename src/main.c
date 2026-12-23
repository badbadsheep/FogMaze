#include "../inc/game.h"
#include "../inc/maze.h"
#include <stdio.h>      // printf
#include <windows.h>    // Sleep
#include <time.h>       // random time seed

int main(void)
{
    // srand以UTC时间作随机种子，决定整条随机数序列，rand() 负责依次取出序列中的数字。用来生成随机迷宫的基础，在每次运行程序的第一时间启动，因此放在main了喵。
     srand((unsigned int)time(NULL));  
     
     // 强制让控制台用UTF-8输出，防止Unicode变成乱码
     SetConsoleOutputCP(CP_UTF8);

     // 迷宫初始化，获得迷宫数组，调用时直接使用maze[i][j]
     Define_Maze maze = maze_data();


     
     // [TODO-9] 声明玩家并调用 game_init_player(&player)，注意 &
     playerPosition player;
     game_init_player(&player);

     // [TODO-10] 调用 game_timer_start()
     game_timer_start();


     // [TODO-11] while(1)：读输入 → 试移动 → printf 顶替绘制 → 胜利则 break → Sleep(30)
    while(1)
    {
        int dx=0,dy=0;
        if(game_read_direction(&dx,&dy))
        {
            game_try_move(&player,maze,dx,dy);

        }
        printf("坐标(%d,%d),用时%.0f秒\n",player.x,player.y,game_timer_elapsed());
    
        if(game_is_win(&player))
        {
            break;
        }
        Sleep(30);
    }

     // [TODO-12] printf 打印 game_timer_elapsed()
    printf("你太牛了!用%0.f秒就通关了\n",game_timer_elapsed());
    return 0;

}


/*单纯是用来打印迷宫的测试代码 可用可删*/

//           for (int i=0; i<MAZE_SIZE; i++){
//                for (int j=0; j<MAZE_SIZE; j++){
//                     if (maze[i][j] == 0) {
//                          printf("██");
//                     }else {
//                          printf("  ");
//                     }
//                }
//             printf("\n");
//             }
// printf("\n按回车键退出...");
// getchar(); //防止直接关闭终端窗口
//     return 0;