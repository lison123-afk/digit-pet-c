## 🐞 代码编译与工程配置排错记录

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



### 4. Git 提交失败：工作区干净 (working tree clean)
*   **问题现象**：执行 `git add .` 和 `git commit` 时，终端提示 `nothing to commit, working tree clean`。
*   **原因分析**：`git clone` 生成的 Git 仓库是 `digit-pet-c` 子文件夹，但代码文件最初建在了它的上一级目录（`gitdigitpet`）。Git 无法追踪仓库根目录之外的文件。
*   **解决方法**：将所有的 `.c` 和 `.h` 源文件移动至 `digit-pet-c` 仓库文件夹内，再次执行 `git status`，Git 成功识别到未追踪的文件，随后正常提交。