# FogMaze 实验报告

## 项目简介

### 玩法介绍
FogMaze（迷雾迷宫）是一个CLI界面的走迷宫小游戏。玩法很简单，使用键盘的WASD，操控玩家走到出口即可。迷宫大小为31*31的正方形采用？？？随机生成，且有计时功能，双击exe即可运行，非常适合与好朋友一决高下！

> github项目链接：https://github.com/badbadsheep/FogMaze

### 人员分工

**参与人员：高一杨、游昊天、蒋星宇**

项目文件树与具体分工如下：

```
FogMaze/
│
├── inc/
│   ├── game.h      #（与下对应）
│   ├── maze.h
│   └── render.h
│
├── src/
│   ├── main.c      # 高一杨、游昊天：各功能调度与集成
│   ├── game.c      # 游昊天：玩家行为检测、计时功能、游戏机制
│   ├── maze.c      # 高一杨：随机迷宫生成算法
│   └── render.c    # 蒋星宇：迷宫界面实时渲染
│
│
└── README.md       
```

下面是报告正文：

# 正文

## 模块设计

怎么从头设计出一个个模块？我们三人在讨论中发现，可以采用“功能驱动型”的提问方式，代入玩家视角，看看从头到尾会发生什么，不断一点点确定出各个模块的功能。在遵守容易分工的基本原则下，我们针对玩法提出了以下问题：

1. 地图生成时，大小？通路墙壁怎么区分？答案路线怎么生成？入口出口在哪里？
2. 怎么实时检测玩家位置？如何记录玩家坐标？从何时开始计时？
3. 如何做到只渲染玩家半径5格内的迷宫？
4. 怎么把上述功能全串起来？各个函数名接口怎么一致？

面对以上问题，我们逐步讨论出了以下运行架构：
```
main.c  作为总程序入口，进入game.c
|
game.c  开始计时，每当按下WASD前就检测一次玩家坐标，把坐标传给render.c
|
render.c 同时调用maze.c生成随机地图，根据玩家坐标绘制11*11可见区域
|
game.c 检测坐标、判定...
|
render.c 读取坐标并绘制...
|
...
|
game与render循环配合，直至检测到玩家到达出口，返回main.c结束整个进程
```

**总结来说，只有四个主要模块**
|   |   |
|---|---|
main.c | 主程序入口，将各个模块集成
maze   | 随机迷宫的初始生成，被render与game调用
render | 迷宫的具体渲染，解决如何只渲染半径5格的迷宫
game   | 整个游戏的机制判定，玩家行为检测等，与render配合。

之后，我们根据“功能”确定了需要什么“函数”，进而在.h头文件里约定好了函数名、宏、结构体等等，方便团队合作。（此处不赘述，详见源代码`inc`文件夹）

## 本人负责板块

本人负责随机迷宫生成、main.c功能集成2大板块。

### 随机迷宫的生成

#### 前置工作
编写代码时我的思路是，先不急着解决“如何生成”，应首先想好“生成后怎么给别人用”，因为这会决定前者怎么写。那么迷宫应该怎么被game.c与render.c调用呢？当时考虑了两个方案：

1. maze.c提供maze_generate函数，其他板块直接调用，自己现场生成一个迷宫再使用。
2. maze.c自己生成并储存迷宫，其他板块只可访问不可修改。

细想后发现方案2是合理的，因为迷宫每次随机生成，方案1无法保证game.c与render.c拿到完全相同的迷宫。顺着方案2细想，如何让其他板块可以来访问迷宫？于是我定义了maze_data函数与Define_Maze变量类型(在这里使用const类型，防止通过指针访问修改数据)：

```c
//用来获得迷宫数据的函数，返回值是指向首元素的指针
int (*maze_data(void))[MAZE_SIZE]

//自定义Define_Maze，变量类型为const int(*)[MAZE_SIZE]（指向迷宫首行的指针）
typedef const int (*Define_Maze)[MAZE_SIZE];
//这样其他模块只需要写 Define_Maze maze = maze_data(); 即可获得迷宫信息

```

而在maze.c相对应的，使用static静态储存一个迷宫即可：
```c
//迷宫数组初始化，墙壁为0，通道为1。初始状态全为0
static int maze[MAZE_SIZE][MAZE_SIZE] = {0};

//迷宫生成函数，直接修改maze
void maze_generate(void){
    //具体算法此处省略
}

//迷宫调用函数，返回迷宫的首地址，使其他模块可直接使用maze[i][j]来访问迷宫
Define_Maze maze_data(void){ 
     return maze; //其实可以与迷宫生成函数合并 但单独出来可适当增加可读性
}
```

**OK，做好接口工作后，下面便是重头戏——如何随机生成一个迷宫？**

目前迷宫的形态是一个


#### 方向的选择
怎么选方向呢？直观想法是利用随机种子，生成1234这四个随机数，分别代表上左下右。选到1234哪个数字就去判定哪个方向是否可以走。  
上面是先抽方向再判断能不能走。设想可否：先判断能不能走，再在剩下的可能里抽方向？  
最终代码兼具了上述两种想法，哈哈我全都要!为了区分四种方向各自的限制，使用了for循环加switch-case分支：

```c
srand((unsigned int)time(NULL));  
int get_direction(int x, int y){
     
     int a=x, b=y;
     int direc_option[4];
     int options_num=0, random_result=0;
          //先判断是否为墙壁，再判断2格后是否可以走（防止数组越界访问）
     for (int direc=1, opt=0; direc<=4; direc++){
          int x=a, b=y;
          switch (direc){
               case 1:           
                    if((++y != 0) && maze[x][y+2] != 0){
                         direc_option[opt++]= 1;
                         options_num++;
                         break;}
               case 2:
                    if((--x != 0) && maze[x-2][y] != 0)
                         direc_option[opt++] = 2;
                         options_num++;
                         break;
               case 3:
                    if((--y != MAZE_SIZE-1) && maze[x][y-2] != 0)
                         direc_option[opt++] = 3;
                         options_num++;
                         break;
               case 4:
                    if((++x != MAZE_SIZE-1) && maze[x+2][y] != 0)
                         direc_option[opt++] = 4;
                         options_num++;
                         break;
          }
     }
     if (options_num == 0){
          return 0;
     }
     random_result = direc_option[rand() % options_num];
     return random_result;
}     
```
这一块代码比较重要，因此我单独进行了测试，即给函数传入多个形参并加入printf。

![](images/2026-12-19-22-28-42.png)

结果相当诡异，在50和1653418349反复横跳，逐行调试的时候才发现异常。

![](images/2026-12-19-22-34-18.png)

1. x++后缀表达式会改变x的原有值，导致受判断的不是原来的坐标（输入的x值为1，结果半路变成了2）
2. if没加大括号！导致options_num持续增加至4，最终越界访问.
3. xy坐标轴，原点在左上角！所以向上与向下的y坐标变化写反了。

调整后，使用如下测试代码，输入了诸多种情形，都能生成正确的随机数。
```c
//引用略
int main(){
    srand((unsigned int)time(NULL)); 
    int x=0, y=0;
    scanf("%d %d",&x,&y);
    
    for(int i=0; i<10; i++){
        int a = get_direction(x,y);
        printf("%d",a);
    }
}
```
![](images/2026-12-19-23-13-34.png)















# 后记

其实，FogMaze的前身是一个叫做mikumikucode的项目。当时的我们为mikumikucode设计了极为强大的功能——Base家族解码，URl解码，古典密码加解密，压缩包口令爆破...企图打造一个用于CTF的Misc赛道的集大成者解码工具。

然而，当时的我们使用Codex直接生成了项目源码。虽然最终功能强大、视觉美观，可由于过程中过分依赖ai，最终对于C语言编程能力的提升效果甚微，更不提有什么成就感之类。

我们痛定思痛，决定舍弃部分功能性，从0开始设计一个真正属于自己的项目，以战促学。于是FogMaze诞生了，一个轻量化的小游戏。虽然最终呈现效果仍有很大的改进空间，但全程的游戏策划、玩法设计、接口设计、功能调度、函数编写...全部由我们3位“人类”自己设计！

源文件里的每一行代码、README、包括这份实验报告，都来自真实的键盘敲击...

为了怎么随机生成迷宫争论不休，为了试图检测玩家行为而挠头抓耳，为了学会git操作而折腾一晚上...或许这才是程序设计的乐趣吧！

