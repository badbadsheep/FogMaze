#ifndef RENDER_H
#define RENDER_H

/* 组员 C 的画面接口：main.c 只需调用这三个函数，无需关心绘制细节 */
#include "maze.h"     /* Define_Maze / MAZE_SIZE / DESTINATION_X / DESTINATION_Y */
#include "game.h"     /* playerPosition */

/* 终端初始化：UTF-8、隐藏光标、清一次屏。可省略，render_draw 会自动调用 */
void render_init(void);

/* 绘制一帧：以玩家为中心的 11x11 视野 + 用时（不清屏，覆盖绘制，无闪烁） */
void render_draw(Define_Maze maze, const playerPosition *player, double elapsed);

/* 游戏结束：恢复终端光标与颜色 */
void render_restore(void);

#endif
