/*
 * render.c —— 组员 C：迷宫画面呈现
 * ------------------------------------------------------------------
 * 职责：终端初始化 / 11x11 迷雾视野 / 元素绘制 / 光标定位刷新 / 终端恢复
 * 边界：只读迷宫数据（迷雾不改地图），不处理移动和碰撞。
 *
 * maze[x][y]，x 是横向、y 是纵向（与 maze.c / game.c 一致）。
 *
 /*
 * render.c —— 组员 C：迷宫画面呈现
 * ------------------------------------------------------------------
 * 职责：终端初始化 / 11x11 迷雾视野 / 元素绘制 / 光标定位刷新 / 终端恢复
 * 边界：只读迷宫数据（迷雾不改地图），不处理移动和碰撞。
 *
 * maze[x][y]，x 是横向、y 是纵向（与 maze.c / game.c 一致）。
 *
 * main.c 里的调用方式（接口声明在 inc/render.h）：
 *     Define_Maze maze = maze_data();
 *     playerPosition player;
 *     game_init_player(&player);
 *     game_timer_start();
 *     render_init();                                   
 *     while (1) {
 *         int dx, dy;
 *         if (game_read_direction(&dx, &dy))
 *             game_try_move(&player, maze, dx, dy);
 *         render_draw(maze, &player, game_timer_elapsed());
 *         if (game_is_win(&player)) break;
 *         Sleep(30);
 *     }
 *     render_restore();
 *     printf("通关！用时 %.1f 秒\n", game_timer_elapsed());
 * ------------------------------------------------------------------
 */

#include <stdio.h>
#include <stdlib.h>       /* system("cls") */
#include <windows.h>      /* 控制台 API */

#include "../inc/render.h"

/* ===== 可调参数 ===== */
#define VIEW_R     5                     /* 视野半径：上下左右各 5 格 */
#define VIEW_SIZE  (VIEW_R * 2 + 1)      /* 11 -> 11x11 视野 */
#define ORIGIN_X   2                     /* 画面左上角所在列 */
#define ORIGIN_Y   2                     /* 画面左上角所在行 */
/* B 的 game.c 里 w 令 dy=+1、s 令 dy=-1（y 增大表示“上”）。
   屏幕行号却是往下增大，所以绘制时把 y 反过来映射，w 才会真的向上走。
   若把 game.c 的 dy 改号，这里同步改成 1 即可。 */
#define Y_DIR     (-1)                   /* 迷宫 y -> 屏幕行的方向 */

/* 颜色：直接拼成 SetConsoleTextAttribute 需要的属性值 */
#define C_WALL   (FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE)
#define C_PLAYER (FOREGROUND_INTENSITY | FOREGROUND_GREEN)
#define C_EXIT   (FOREGROUND_INTENSITY | FOREGROUND_RED | FOREGROUND_GREEN)
#define C_TEXT   (FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE)

/* ===== 模块内部状态（外部看不到） ===== */
static HANDLE              g_out          = NULL;   /* 控制台输出句柄 */
static CONSOLE_CURSOR_INFO g_old_cursor;            /* 备份原光标状态 */
static int                 g_cursor_saved = 0;
static int                 g_ready        = 0;      /* 是否已初始化 */

/* 小工具：把光标移到屏幕 (x, y)，之后的 printf 从这里开始写 */
static void goto_xy(int x, int y)
{
    COORD pos;
    pos.X = (SHORT)x;
    pos.Y = (SHORT)y;
    SetConsoleCursorPosition(g_out, pos);
}

/* ---------- 1. 终端初始化 ---------- */
void render_init(void)
{
    if (g_ready) return;

    g_out = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleOutputCP(CP_UTF8);                 /* Unicode 方块不乱码 */

    /* 隐藏光标，免得它在迷宫里一闪一闪 */
    if (GetConsoleCursorInfo(g_out, &g_old_cursor)) {
        CONSOLE_CURSOR_INFO hidden = g_old_cursor;
        hidden.bVisible = FALSE;
        SetConsoleCursorInfo(g_out, &hidden);
        g_cursor_saved = 1;
    }

    system("cls");   /* 只清屏一次；之后靠覆盖绘制，所以不会闪 */
    g_ready = 1;
}

/* ---------- 2. 绘制一帧 ---------- */
void render_draw(Define_Maze maze, const playerPosition *player, double elapsed)
{
    int row, col;
    if (!g_ready) render_init();

    /* 顶部：标题 + 用时。%6.1f 定宽，数字变长也不留残影 */
    goto_xy(ORIGIN_X, 0);
    SetConsoleTextAttribute(g_out, C_TEXT);
    printf("FogMaze    用时: %6.1f 秒          ", elapsed);

    /* 11x11 视野：每帧把同一块区域整体覆盖，不清屏 -> 无闪烁 */
    for (row = -VIEW_R; row <= VIEW_R; row++) {
        /* 一行只定位一次光标，然后连续打印 11 格 */
        goto_xy(ORIGIN_X, ORIGIN_Y + row + VIEW_R);
        for (col = -VIEW_R; col <= VIEW_R; col++) {
            int mx = player->x + col;            /* 横向偏移对应 x */
            int my = player->y + row * Y_DIR;    /* 纵向偏移对应 y */

            if (row == 0 && col == 0) {          /* 玩家永远在视野正中 */
                SetConsoleTextAttribute(g_out, C_PLAYER);
                printf("██");
            }
            else if (mx == DESTINATION_X && my == DESTINATION_Y) {
                SetConsoleTextAttribute(g_out, C_EXIT);   /* 出口 */
                printf("██");
            }
            else if (mx < 0 || mx >= MAZE_SIZE ||
                     my < 0 || my >= MAZE_SIZE ||
                     maze[mx][my] == ISWALL) {            /* 墙 / 越界当墙：迷雾 */
                SetConsoleTextAttribute(g_out, C_WALL);
                printf("██");
            }
            else {                                       /* 可走的路 */
                SetConsoleTextAttribute(g_out, C_TEXT);
                printf("  ");
            }
        }
    }

    /* 底部：图例与操作说明 */
    goto_xy(ORIGIN_X, ORIGIN_Y + VIEW_SIZE + 1);
    SetConsoleTextAttribute(g_out, C_TEXT);
    printf("绿块=玩家  黄块=出口  灰块=墙    WASD 移动          ");

    fflush(stdout);
}

/* ---------- 3. 终端恢复 ---------- */
void render_restore(void)
{
    if (!g_ready) return;

    SetConsoleTextAttribute(g_out, C_TEXT);              /* 颜色还原 */
    if (g_cursor_saved)
        SetConsoleCursorInfo(g_out, &g_old_cursor);      /* 光标还原 */
    goto_xy(0, ORIGIN_Y + VIEW_SIZE + 3);                /* 光标移到画面下方 */
    fflush(stdout);
}
