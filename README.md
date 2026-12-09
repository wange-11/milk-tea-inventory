# 奶茶店商品库存管理系统

《C++ 程序设计（强）》课程设计 · 课程编号 GBK2200005 · 2026 秋季学期

小组成员：赖嘉豪、王嘉尧、年国航、梁原昊

## 1. 题目与自选场景

（本节由年国航补充：题目说明、奶茶店库存场景、为什么选这个场景）

## 2. 功能列表

（本节由年国航补充：10 项菜单功能与低库存预警特色功能）

## 3. 目录结构

```
milktea/
├── include/
│   └── product.h        公共接口：Product / Node 结构体与全部函数声明
├── src/
│   ├── list_core.cpp    单链表核心（赖嘉豪）
│   ├── file_io.cpp      文件读写（王嘉尧）
│   ├── input_util.cpp   键盘输入（王嘉尧）
│   ├── display.cpp      输出呈现（年国航）
│   ├── crud.cpp         业务操作（年国航）
│   ├── sort_stat.cpp    排序、统计、低库存预警（梁原昊）
│   └── main.cpp         主菜单与主循环（梁原昊）
├── data/
│   └── products.txt     样例数据
├── tests/
│   └── bad_data.txt     容错测试数据
├── docs/                场景定义书、接口说明、测试用例表、开发日志
├── build/               编译输出（已被 .gitignore 忽略）
├── CMakeLists.txt       CMake 构建脚本
└── README.md
```

## 4. 团队成员与分工

| 成员 | 负责模块 | 源文件 | 开发分支 |
|---|---|---|---|
| 赖嘉豪 | 公共接口与单链表核心 | `include/product.h`、`src/list_core.cpp` | `feat/list-core` |
| 王嘉尧 | 文件读写与键盘输入 | `src/file_io.cpp`、`src/input_util.cpp` | `feat/file-io` |
| 年国航 | 输出呈现与业务操作 | `src/display.cpp`、`src/crud.cpp` | `feat/crud` |
| 梁原昊 | 排序统计预警与主控 | `src/sort_stat.cpp`、`src/main.cpp` | `feat/sort-main` |

## 5. 编译与运行

### 5.1 环境要求

- 支持 C++17 的编译器：g++ 16.2 或 Visual Studio 2022/2026（MSVC）
- 源码统一使用 UTF-8 编码
- 数据文件：`data/products.txt`

### 5.2 方式一：g++（推荐，与组内约定一致）

在仓库根目录执行：

```bash
g++ -std=c++17 -Wall -Wextra -O2 src/*.cpp -o build/milktea.exe
./build/milktea.exe
```

### 5.3 方式二：Visual Studio（CMake）

1. 用 Visual Studio 的「打开本地文件夹」打开仓库根目录；
2. VS 读取 `CMakeLists.txt` 自动生成配置，选择 `x64-Debug` 或 `x64-Release`；
3. 生成目标 `milktea` 后按 F5 运行（`VS_DEBUGGER_WORKING_DIRECTORY` 已设为仓库根目录，程序能按相对路径找到 `data/products.txt`）。

也可以在 Developer Command Prompt 中手动编译：

```bat
cl /nologo /std:c++17 /utf-8 /EHsc /W3 /I include src\*.cpp /Fe:build\milktea.exe
```

### 5.4 方式三：Dev-C++

Dev-C++ 自身不带编译器，需要在「工具 → 编译选项 → 目录」中指向本机 MinGW-w64（例如 WinLibs）的 `bin` 目录，或改用方式一、方式二。仓库不内置编译器。

### 5.5 中文乱码

Windows 控制台默认不是 UTF-8，运行前先切换编码：

```powershell
chcp 65001
```

MSVC 编译时必须带 `/utf-8`（`CMakeLists.txt` 中已配置），否则中文菜单会乱码。

### 5.6 编译验证记录

| 编译方式 | 环境 | 结果 |
|---|---|---|
| g++ | GCC 16.2（`-std=c++17 -Wall -Wextra`） | 组内验证通过 |
| MSVC | Visual Studio 2026 / cl 14.52 | 12-09 本机验证：`src/list_core.cpp` 编译无警告 |
| Dev-C++ | 未内置 MinGW | 需自行配置编译器 |

> 完整链接需要一个 `src/main.cpp`（M1 阶段由梁原昊提交）；在此之前可用 `cl /c` 或 `g++ -c` 做单文件编译检查。

## 6. 样例数据

`data/products.txt` 每行一条记录，字段顺序为「编号 商品名 单价 库存」，空格分隔：

```
1 珍珠奶茶 12.5 50
2 柠檬水 8.0 3
3 美式咖啡 15.0 20
4 芋圆奶茶 14.0 0
```

空行与 `#` 开头的注释行会被跳过；字段数不足或超出、数值为负、编号重复的行会被跳过并提示行号。
