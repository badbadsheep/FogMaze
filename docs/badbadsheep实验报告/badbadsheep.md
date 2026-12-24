# FogMaze 实验报告

### 玩法简介
FogMaze（迷雾迷宫）是一个CLI界面的走迷宫小游戏。玩法很简单，使用键盘的WASD，操控玩家走到出口即可。迷宫大小为31*31的正方形采用DFS递归算法随机生成，且有计时功能，双击exe即可运行，非常适合与好朋友一决高下！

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
│   ├── main.c      # 游昊天：各功能调度与集成
│   ├── game.c      # 游昊天：玩家行为检测、计时功能、游戏机制
│   ├── maze.c      # 高一杨：随机迷宫生成算法
│   └── render.c    # 蒋星宇：迷宫界面实时渲染
│
│
└── README.md       
```

各文件负责功能：

|   |   |
|---|---|
main.c | 主程序入口，将各个模块集成
maze.c   | 随机迷宫的初始生成，被render与game调用
render.c | 迷宫的具体渲染，解决如何只渲染半径5格的迷宫
game.c   | 整个游戏的机制判定，玩家行为检测等，与render配合。

**下面是报告正文，主要围绕我负责的随机迷宫生成算法展开：**

# 正文

## 随机迷宫的生成(maze.c)

### 前置工作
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

**OK，做好接口工作后，下面便是重头戏——如何随机生成一个迷宫？** 是“砌墙”还是“开路”？仔细想来开路应该是合理的选择，因为开路的思路和玩家游玩的思路是相符的——随便走，走到出口就停，留下的轨迹就可以作为迷宫的正确路线，再“节外生枝”混淆一下视听便做成迷宫了。所以，可以设置好起点与终点，让“吞噬者”随机吞噬路线，直至走到出口。之后再回到之前的节点，把所有没有走过的路探索一遍即可。

因此，我总结出3个关键点：每一步怎么选方向、遇到死胡同的回溯、节外生枝的具体方法。下面将依次讲述：

### 方向的选择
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

![](images\2026-12-19-22-28-42.png)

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

接下来可以开始想想怎么修改迷宫了。

### eater结构体与回溯

由于每一个点都涉及x y两个坐标，考虑使用结构体将他们整合起来。怎么调用呢？我引入了结构体指针来进行调用，同时还可以通过地址来修改eater的实时坐标：
```c
//开路的eater结构体，修改迷宫本体使用maze[x..][y..]
typedef struct eater{
     int x;
     int y;
}Eater;

Eater eater = {1, 1};
Eater *ptr = &eater; 

```

此时，基本的1234情况已经解决，那么0情况的死胡同呢？我们需要回溯到之前一个选择，选择另一种可能的方向来尝试！那么可以保存历史，且回头尝试时依次尝试上一个选择的机制是什么呢？

栈操作是再好不过的选择了！于是我使用stack数组模拟栈，储存每一次指向eater的指针：

```c
Eater *ptr = &eater; 

//把每次2步的末端指针坐标入栈，用来回溯
Eater *stack[1000];
int top = -1;
```

这时就可以针对4种不同方向，写一个switch-case分支：

```c
switch(direction){
          case 1:
               stack[++top] = ptr;
               for(int i=0; i<2; i++){
                    ptr -> y--;
                    maze[ptr->x][ptr->y] = 1;
               }
               break;
          
          //234略...

          case 0 ://如果是死胡同，就需要回溯！出栈并退回原坐标
               ptr = stack[--top];
}          
```

使用下面的代码进行测试：

```c
//引用和函数定义略
int main(){
         srand((unsigned int)time(NULL));  
     for(int i=0; i<200; i++){
          eat_wall(ptr);
     }

     for(int i=0; i<31; i++){
          for (int j=0; j<31; j++){
               printf("%d",maze[i][j]);
          }

          printf("\n");
     }
}
```

初见雏形了！然而细看，回溯机制并没有发挥作用，eater吃掉的路是单独一条线：

![](images/2026-12-20-11-53-04.png)

调试运行时发现，当运行到eater的switch-case分支时，x和y的值显示-var-create？

![](images/2026-12-20-12-02-14.png)

搜索资料后才知道监视窗口只显示当前函数作用域中的独立变量，而x y是eater结构体里的，故应该用eater.x eater.y来调用。将宏MAZE_SIZE调小成21，将循环次数i设置为200，使eater陷入死胡同，再断点打在case0处进行调试：

如图，在栈顶top=20时陷入死胡同，ptr值为`0x7ff7ffb23f08`

![](images/2026-12-20-12-14-41.png)

再按下F11，结果ptr的值仍然是`0x7ff7ffb23f08`！这说明栈里存的东西都是一模一样的。仔细审查栈相关代码，发现`Eater *stack[1000];`实际上储存的是“eater结构体所在的地址”，而每次的`stack[++top] = ptr;`是把这个地址入栈，即从头到尾栈里装的都是相同的地址，而没有储存到具体的值。

于是进行修改，让栈直接储存具体的结构体数据。利用指针修改eater的思路是正确的,无需修改，所以只需要修改储存方式就好了，因此只需要加减几个小小的*即可：

```c
Eater stack[255]; //所有可能的位置只有15*15=255个位置，因此最多255
//...
stack[++top] = *ptr; //switch-case 分支里

case 0 ://如果是死胡同，就需要回溯！出栈并用历史坐标赋值
     *ptr = stack[top--];//case0没有入栈 栈顶就是历史 因此使用后缀表达式
```
添加抵达终点才停止的条件后，运行后成功得到了0和1组成的迷宫！

为了方便观察，把0和1替换成Unicode字符直观地查看一下：

```c
     if (maze[i][j] == 0) {
          printf("██");
     }else {
          printf("  ");
     }
```
![](images/2026-12-20-13-24-39.png)

效果不错，当然问题也很明显，eater并没有吞噬掉所有可能的路线，一旦碰到终点就立刻停止了，运气好的时候甚至可以一命通关XD

![](images/2026-12-20-13-28-11.png)

所以接下来需要结合回溯机制进行更充分的吞噬。

### 充分吞噬

“充分”的关键在于，要把没有探索过的路都探索一遍，因此设想应该在每个节点处储存“还有哪些方向没有被探索”，回溯的时候从没有探索的方向里任意挑选一个即可。为了将坐标和未探索数结合，考虑给eater结构体加2个成员：

```c
typedef struct eater{
     int x;
     int y;
     int direc_top; //栈顶信息需要储存，否则回溯时不知道剩下哪些方向。
     int direc_option[4]; //保存剩下的方向信息
}Eater;
```

怎么实现“每次回溯时，随机选择上次没有走过的路线” ？试图采用在入栈的时候就实现随机性，然后正常进行栈操作就好了。这么看来，我们需要栈里套一个栈。一个是`stack`用来储存节点，另一个是`direc_option`用来储存未尝试过的方向数字。

具体实现的话，先获取所有可能的方向，然后按顺序储存到一个临时数组，最后再打乱入栈。可以先写一个洗牌函数（费雪-耶茨洗牌算法）：
```c
void shuffle(int a[], int num){ //只对前num个数字进行重新排列
     int temp;
     for (int i=0; i < num-1; i++){ //洗num-1次
          int which = rand() % (num - i) ;
          
          temp = a[which];
          a[which] = a[num - i - 1];
          a[num - i - 1] = temp;         
     }
}
```

**整个充分吞噬的流程可以这么划分**：

单次过程：
储存当前坐标与可选的方向 --> 从当前记忆任意选择一个方向 --> 吞噬并储存坐标 --> 直到遇到死胡同(0)

整体过程：
遇到0 -->  回溯到`direc_option`栈选择另一条路 --> （循环单次过程） --> `direc_option`栈空时，则回溯到`stack`栈选择另一个节点 --> `stack`栈空，结束

由于我们的地图设置为了奇数，因此当所有选择都遍历后，必定会抵达`(DESTINATION_X, DESTINATION_Y)`的坐标！

然而尝试运行后不尽人意，迷宫变成了单方块生存：

![](images/2026-12-21-21-13-21.png)

调试的时候发现了几个重要问题：
1. 一开始的while循环里，储存记忆的函数触发条件不对：
```c
Define_Maze maze_data(void){ 
     do{          
          if ((eater.direc_top != -1)){
               store_direc_and_pos(eater.x, eater.y);
          }
          eat_maze();
     }while(stack_top != -1);

     return maze; 
}
```

一开始direc_top是-1，因此直接进入eat_maze函数，进而在choose_directioin函数里：

```c
int choose_direction(void){
     int direction = ptr->direc_option[ptr->direc_top--];
     return direction;
}
```

`[ptr->direc_top--];`会让栈顶直接指向-2导致越界访问，如图所示：

![](images/2026-12-21-21-44-27.png)

因此可以考虑，一开始就对起点的方向选择做初始化，即函数第一行就先调用一次store，顺便把do-while简化成while：

```c
Define_Maze maze_data(void){ 
    
    store_direc_and_pos(eater.x, eater.y);
    
    while(stack_top != -1){        
          if ((eater.direc_top != -1)){
               store_direc_and_pos(eater.x, eater.y);
          }
          eat_maze();
        }

     return maze; 
}
```

然而在简化之后也是有问题的。每次回溯的时候会触发一次储存记忆，这样会把旧数据又入栈一遍，从而导致混乱。（如节点一有123方向，回溯回到节点一时又会把12录入一遍）因此，问题在于，**如何在合适的时机触发记忆机制？** 上述代码写的是一个对top的判断，`!= -1`即不空栈时才进行记忆储存。问题在于“回溯探索另外方向时”，栈也满足非空，可这时并不应该触发记忆。一个变量对应了两种状态，无法判断。

为了实现“第一遍踏上土地才触发记忆”，考虑再给eater引入一位成员！帮助判断前面的区域是否被探索过，再修改完相关代码即可正常工作。
```c
typedef struct eater{
     int x;
     int y;
     int flag;//未探索时为0，一旦被探索就变成1
     int direc_top;
     int direc_option[4];
}Eater;
```

...


_凌晨面对电脑进行着繁琐的修改，难免有些烦躁。病因是结构体里套数组的设计，有些太过冗杂了，所有改动发生在同一个栈上，栈负责copy了一个副本保存起来用来之后回溯。其实写到一半就在想，自己的设计似乎称不上是优美，有没有优雅简洁的写法？_

_好奇上网搜索，真的有了意外发现——**DFS算法**_

### DFS

原来，智慧的先辈早就想出了一种名为DFS的算法（Depth-First Search 深度优先搜索），核心是“沿着一条路尽可能往深处探索，直到无法继续，再退回上一个还有其他选择的位置”，和我的大致思路有异曲同工之妙。但区别关键在于实现的具体路径：

DFS的经典实现方式包括递归（Recursive DFS）以及显式栈 （Iterative DFS）大致区别如下

|||
|---|---|
递归 DFS	|工作栈 DFS|
dfs(nx, ny)	|stack[++top] = next
函数调用栈	|自己创建的数组栈
函数返回	|top--
自动保存父节点的循环进度	|回到父节点后重新检查方向

其中递归的实现方式更为优雅，巧妙利用了C语言的函数调用栈机制，自动实现了回溯。于是我准备推翻原来代码，用递归重写一遍，每次递归进入更深层次，一旦没有活路就自动走出当前栈帧，从而自动实现回溯。如图：

```
dfs(1,1)       
  └─ dfs(1,3)  ← 进入dfs(1,5)前，保存自己的坐标、方向数组、i等各个参数
       └─ dfs(1,5)
```

于是，我们用于储存记忆、条件回溯的冗长代码，立即简化为了一个简单的递归。此时甚至连结构体都不需要了，因为可以每次调用函数dfs(int x, int y)时便相当于储存了坐标！并且，直接让eater当场判断选择一个可以走的方向就好了，并不需要记住之前哪些路没有走过。

修改后核心代码如下：
```c
void dfs_eat_maze(int x, int y){
     //传入的x y形参做函数实参
     int direction = get_direction(x, y);

     switch(direction){
          case 1:
               for(int i=0; i<2; i++){
                    maze[x][y--] = 1;
          }
          break;

          case 2:
               for(int i=0; i<2; i++){
                    maze[x--][y++] = 1;
               }
               break;

          case 3:
               for(int i=0; i<2; i++){
                    maze[x][y++] = 1;
               }
               break;

          case 4:
               for(int i=0; i<2; i++){ 
                    maze[x++][y] = 1;
               }
               break;
     
          case 0:return;

     dfs_eat_maze(x, y); //递归调用
}
```

运行起来发现每次是单线卡在死胡同里，推测是递归的回溯有问题：

![](images/2026-12-22-10-43-23.png)

![](images/2026-12-22-10-44-14.png)

把断点打在dfs_eat_maze函数里发现了问题。get_direcion发生在每次吞噬的最前面，因此每次节点实际上只选择了1个可能的方向。当递归到下一级时，父节点函数已经接近尾声了，导致函数栈帧里只保存了这一个方向，回溯时无法尝试另外的方向了。

![](images/2026-12-22-10-46-20.png)

怎么改呢？引入数组来存储待探索方向？那又回到之前的记忆储存去了。可以循环+判断！只要有活路，就重新获得方向，吞噬迷宫：

`while(get_direction(x, y) != 0)`

记忆数组是“我”在记录方向，而循环+判断是让迷宫自己记录方向！真巧喵。

调试的时候还有些小问题，比如x++会让原来的父节点坐标发生改变，依次一一修正...

最后测试运行时，屏幕上终于出现了完美的迷宫！ฅ(≧▽≦)ฅ

![](images/2026-12-22-11-09-57.png)

此时，随机迷宫生成的功能已经大致实现。精益求精，下面对代码进行一些优化工作——

### 代码优化

#### 上点强度
首先有一个很明显的可优化之处——迷宫难度太低了！DFS算法生成的迷宫，正确路线只有一条，并且过于明显；死路多但是长度短，因此没有混淆作用。于是我考虑在迷宫生成完之后，随机挑选某些墙壁进行打通，从而增加岔路来提升难度。

可以让随机种子rand对100取余+条件判断来实现，并且规定宏变量，方便以后修改概率：
```c
#define TROUBLE_MAKE_PCT 99 //打通墙壁の百分之概率

//...

//随机打通墙壁的概率
int trouble_make_p (void){
     int p = rand() % 100;  // 0到99的随机数
     if ( p < TROUBLE_MAKE_PCT ) return 1;
     return 0;
}

// 随机打通部分墙壁来增加难度
void trouble_maker(void){
     //遍历场上所有点位（除墙壁）
     for (int i=1; i < MAZE_SIZE-2; i++){
          for (int j=1; j < MAZE_SIZE-2; j++){
               if(maze[i][j] == 0 && trouble_make_p()){
                    maze[i][j] = 1;
               }
          }
     }
}
```

概率调到10%的时候大概长这样：

![](images/2026-12-23-11-34-32.png)

多次测试后，最终定在3%

![](images/2026-12-23-11-37-11.png)

#### 简化方向判断

当前的方向判断是8个雷霆大switch-case分支。往哪走需要判断一次，怎么吞又要判断一次，实在有些冗杂，能不能巧用“坐标”来大一统？

迷宫有上左下右四个方向，因此我们可以直接在“方向”与“xy变化”之间建立联系，即传入0123方向时不需要第二步判断，就知道该往哪走。什么结构可以根据数字自动取出来方向？数组！

建立一个xy变化量的数组，引入新变量dx dy，并把方向判定，吞噬函数进行对应的优化：

```c
int pos[2][4] = {
     {0, -1, 0, 1},
     {-1, 0, 1, 0}
};
//...
for (int i=0; i<4; i++){ //遍历四个方向
          int dx = pos[0][i];
          int dy = pos[1][i];
          
          if ( x + 2*dx == 0 || 
               y + 2*dy == 0 ||
               x + 2*dx == MAZE_SIZE-1 ||
               y + 2*dy == MAZE_SIZE-1) continue;

          if (maze[x+2*dx][y+2*dy] == 0) {
               option[num] = i;
               num++;
          }
}
//...
    while ((direction = get_direction(x, y)) != -1) {
        int dx = pos[0][direction];
        int dy = pos[1][direction];

        maze[x + dx][y + dy] = 1; //先吃1格

        int new_x = x + 2 * dx;   //变换坐标
        int new_y = y + 2 * dy;

        maze[new_x][new_y] = 1;   //再吃当前格

        dfs_eat_maze(new_x, new_y);
    }
```

运行后可得到正常迷宫。报告写到这时队友也已经把各自部分写完，开始做测试吧！

## 游戏测试

执行以下gcc命令将游戏源代码编译：
`gcc -Wall -Wextra -std=c11 -g -Iinc src/main.c src/game.c src/maze.c src/render.c -o FogMaze.exe`

|参数|	作用|
|---|---|
gcc	|调用 GCC 编译器
-Wall|	开启常见警告
-Wextra|	开启更多警告
-std=c11	|使用 C11 标准
-g|	生成调试信息
-Iinc	|将 inc 加入头文件搜索目录
-o FogMaze.exe|	指定最终输出文件名











## 团队合作
实现一个游戏需要各个模块的配合，那么怎么从头设计出一个个模块？我们三人在讨论中发现，可以采用“功能驱动型”的提问方式，代入玩家视角，看看从头到尾会发生什么，不断一点点确定出各个模块的功能。在遵守容易分工的基本原则下，我们针对玩法提出了以下问题：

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

之后，我们根据“功能”确定了需要什么“函数”，进而在.h头文件里约定好了函数名、宏、结构体等等，方便团队合作。（此处不赘述，详见源代码`inc`文件夹）


判断＞记忆？

# 后记

其实，FogMaze的前身是一个叫做mikumikucode的项目。当时的我们为mikumikucode设计了极为强大的功能——Base家族解码，URl解码，古典密码加解密，压缩包口令爆破...企图打造一个用于CTF的Misc赛道的集大成者解码工具。

然而，当时的我们使用Codex直接生成了项目源码。虽然最终功能强大、视觉美观，可由于过程中过分依赖ai，最终对于C语言编程能力的提升效果甚微，更不提有什么成就感之类。

我们痛定思痛，决定舍弃部分功能性，从0开始设计一个真正属于自己的项目，以战促学。于是FogMaze诞生了，一个轻量化的小游戏。虽然最终呈现效果仍有很大的改进空间，但全程的游戏策划、玩法设计、接口设计、功能调度、函数编写...全部由我们3位“人类”自己设计！

源文件里的每一行代码、README、包括这份实验报告，都来自真实的键盘敲击...

为了怎么随机生成迷宫争论不休，为了试图检测玩家行为而挠头抓耳，为了学会git操作而折腾一晚上...或许这才是程序设计的乐趣吧！



铁杵磨成针，关键在磨喵