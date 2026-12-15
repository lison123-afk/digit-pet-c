##  代码编译与工程配置排错记录

在将单文件程序重构为多文件模块化结构时，遇到了以下编译和运行问题，在此记录并总结：
Week1:
### 1. 头文件找不到报错 (fatal error)
*   **问题现象**：在 `main.c` 中引入自定义头文件后，编译报错 `fatal error: digitpet.h: No such file or directory`。
*   **原因分析**：C语言中，`#include < >` 尖括号表示让编译器去系统标准库路径查找；`#include " "` 双引号表示优先在当前项目目录查找。使用尖括号导致编译器找不到本地的头文件。
*   **解决方法**：将 `#include <digitpet.h>` 修改为 `#include "digitpet.h"`，顺利通过编译。

### 2. 多文件链接失败 (undefined reference to)
*   **问题现象**：拆分出 `petfunction.c` 后，点击 VS Code 的运行按钮，报错 `undefined reference to 'Sayhello'`。
*   **原因分析**：VS Code 的默认运行插件（Code Runner）底层只执行了 `gcc main.c -o main`，没有将 `petfunction.c` 包含进去。编译器只有函数声明（头文件），找不到函数的具体实现（定义），导致链接阶段失败。
*   **解决方法**：
    1. **终端手动编译**：在终端手动执行 `gcc main.c petfunction.c -o main`，将多个源文件联合编译，问题解决。
    2. **插件配置**：修改 VS Code 的 `settings.json`，将 Code Runner 的 C 语言执行命令从 `$fileName` 修改为 `*.c`，使其自动识别并编译当前目录下的所有 C 文件。

### 3.表达式必须是可修改的左值 (expression must be a modifiable lvalue) (C/C++)
- **问题现象**：`p->name = name;` 编译报错，提示左值不可修改。
- **原因分析**：左值大致是可以放在等号左边、拥有稳定存储空间的量；数组名是数组首地址，属于地址常量，是不可修改的左值，不能直接用 `=` 整体赋值。区分：
  1. `char *name` 指针：指针变量本身可以放等号左边，能赋值；
  2. `char name[N]` 数组：数组名代表固定地址，不能被赋值。
  `属于左值的东西：`
  1. `int a=10` a是左值 可以被修改
  2. `*p` 指针解引用是左值
  3. `结构体成员stu.id`  可以被修改
  4. `arr` 数组名是不可修改左值 例如`int arr[10]`;
  int b[10]; `arr=b`; 报错！
  `属于右值的：没有内存空间，常量数字字符，运算结果 return值 不能取地址 不能改`
  


- **解决方法**：
  ① 结构体成员是数组：用 `strcpy(p->name, name)` 拷贝字符串内容；()
  ② 想要直接赋值：把成员改成 `char *name` 指针（额外注意野指针、生命周期问题）。


### 4. Git 提交失败：工作区干净 (working tree clean)
*   **问题现象**：执行 `git add .` 和 `git commit` 时，终端提示 `nothing to commit, working tree clean`。
*   **原因分析**：`git clone` 生成的 Git 仓库是 `digit-pet-c` 子文件夹，但代码文件最初建在了它的上一级目录（`gitdigitpet`）。Git 无法追踪仓库根目录之外的文件。
*   **解决方法**：将所有的 `.c` 和 `.h` 源文件移动至 `digit-pet-c` 仓库文件夹内，再次执行 `git status`，Git 成功识别到未追踪的文件，随后正常提交。

#### 5. 输入缓冲区大坑（scanf 残留字符 + fflush(stdin) 误区）
- **现象描述**：`scanf("%d", &n)` 遇到字母、符号等非法输入时匹配失败；失败字符留在输入缓冲区，下一轮循环 `scanf` 重复读到残留字符，持续报错死循环。有人尝试用 `fflush(stdin)` 解决，在部分编译器（MSVC）碰巧生效，换到 GCC、Linux 环境就失效、行为不可预测。
- **原理**：C 标准只规定 `fflush` 用于输出流；对普通输入流，`fflush(stdin)` 属于**未定义行为**，不是标准写法，依赖编译器扩展。`fflush(stdout)` 刷新输出是标准合法用法。
- **解决方法**：优先用 `getchar()` 循环读到换行，可移植；如果是课程只在 Windows 跑，`fflush(stdin)` 能跑，但不推荐用于 OJ、竞赛、跨平台项目。

标准稳妥示例片段：
```c
if(scanf("%d", &n) != 1)
{
    printf("not number,please input again!\n");
    int ch;
    while((ch=getchar() )!= '\n'&&ch!=EOF);
    continue;
}
### 6.编写程序的时候一直不写&取地址符号 导致错误 程序卡死 while死循环 一直无法排查
解决方法：每次写scanf之后立刻加& 不要在后面忘掉
原理：scanf需要通过读取改变内存值 而需要加指针覆盖 如果没有指针 传入形参值 scanf会把他当作内存读取 导致完全错误
### 7.指针优先级错误
例如：
int A(int *p)
{
  *(p)++;
  (*p)++;
  *(++p);
}
错误表现 这三个互相写反了 导致在week6的成功次数计算时候 传入指针 然后*(sect)++;
结果外部的sect始终不变
*(p)++ 含义是先解引用 再把p往右移动 而单个sect变量指针向右移动之后没有合法内存 直接错误
(*p)++ 含义是指针不动 解引用的数字值加1
*(p++) 指针先往右移动 再取新位置的值
解决方法 理解含义 根据需要改变的量 从而将某个元素放到括号里 例如 根据没错输入加1 -> 那指针里的值每次加1 那么要变的放括号内(*p)++;

