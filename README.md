# C语言迷宫游戏

一个使用C语言编写的迷宫游戏，提供控制台和图形界面两种版本。

## 功能特点

- 🎮 随机生成迷宫（递归回溯算法）
- 🎯 玩家控制角色寻找出口
- 📊 移动步数统计和位置显示
- 🖥️ 跨平台支持（Windows/Linux/macOS）
- 🎨 多种界面选择：控制台版本和SDL2图形界面版本
- 🎵 实时游戏状态显示
- 🏆 胜利检测和庆祝界面

## 版本说明

### 控制台版本
- `maze_game.c` - 基础版本（Windows优化）
- `maze_game_cross_platform.c` - 跨平台控制台版本
- `maze_game_native_mac.c` - 彩色终端版本
- `maze_game_ascii_art.c` - ASCII艺术版本（推荐）

### 图形界面版本
- `maze_game_gui.c` - 基础SDL2图形版本
- `maze_game_gui_advanced.c` - 高级图形版本（无TTF依赖）
- `maze_game_gui_simple.c` - 简化SDL2版本

### 编译配置
- `Makefile` - 控制台版本编译配置
- `Makefile_gui` - 图形界面版本编译配置
- `install_dependencies.sh` - 自动安装SDL2依赖脚本

## 快速开始

### 1. 安装依赖（仅图形界面版本需要）

```bash
# 自动安装依赖（推荐）
./install_dependencies.sh

# 或手动安装
# macOS:
brew install sdl2 sdl2_ttf

# Ubuntu/Debian:
sudo apt-get install libsdl2-dev libsdl2-ttf-dev

# Arch Linux:
sudo pacman -S sdl2 sdl2_ttf
```

### 2. 编译和运行

#### 控制台版本（无需额外依赖，推荐）
```bash
# ASCII艺术版本（最佳体验）
gcc -Wall -Wextra -std=c99 -o maze_game_ascii maze_game_ascii_art.c
./maze_game_ascii

# 彩色终端版本
gcc -Wall -Wextra -std=c99 -o maze_game_colorful maze_game_native_mac.c
./maze_game_colorful

# 基础控制台版本
make run
# 或手动编译
gcc -Wall -Wextra -std=c99 -o maze_game maze_game_cross_platform.c
./maze_game
```

#### 图形界面版本（推荐）
```bash
# 编译并运行高级图形版本
make -f Makefile_gui run

# 或分步执行
make -f Makefile_gui advanced
./maze_game_gui_advanced
```

#### 编译所有版本
```bash
make -f Makefile_gui all
```

## 游戏说明

### 游戏目标
从起点移动到出口，用最少的步数完成挑战！

### 控制方式

#### 控制台版本
- `W` - 向上移动
- `S` - 向下移动  
- `A` - 向左移动
- `D` - 向右移动
- `Q` - 退出游戏

#### 图形界面版本
- `W` 或 `↑` - 向上移动
- `S` 或 `↓` - 向下移动  
- `A` 或 `←` - 向左移动
- `D` 或 `→` - 向右移动
- `R` - 重新开始游戏
- `ESC` - 退出游戏

### 游戏元素

#### 控制台版本符号
- `#` - 墙壁（无法通过）
- ` ` - 通路（可以移动）
- `P` - 玩家当前位置
- `E` - 出口位置

#### 图形界面版本
- 深灰色方块 - 墙壁
- 白色区域 - 通路
- 蓝色方块 - 玩家位置
- 红色方块 - 出口位置
- 右侧面板 - 游戏信息和控制说明

## 技术实现

### 迷宫生成算法
使用递归回溯算法生成随机迷宫：
1. 从起点开始，标记为已访问
2. 随机选择一个未访问的相邻单元格
3. 移除两个单元格之间的墙
4. 递归访问新单元格
5. 如果没有未访问的相邻单元格，回溯到上一个单元格

### 跨平台兼容性
- Windows: 使用 `conio.h` 的 `getch()` 函数
- Linux/macOS: 使用 `termios.h` 实现自定义 `getch()` 函数

## 系统要求

- C编译器（GCC推荐）
- 支持ANSI C标准
- 终端/命令行环境

## 开发环境

- 语言：C99标准
- 编译器：GCC
- 平台：Windows/Linux/macOS

## 许可证

此项目仅供学习和教育目的使用。
##
 截图预览

### 控制台版本
```
=== 迷宫游戏 ===
使用WASD移动，找到出口(E)!
当前位置: (1, 1)
目标位置: (19, 19)

#####################
#P                  #
# ###################
#                   #
################### #
#                   #
# ###################
#                   #
################### #
#                   #
# ###################
#                   #
################### #
#                   #
# ###################
#                   #
################### #
#                   #
# ##################E
#                   #
#####################
```

### 图形界面版本
- 精美的图形界面
- 实时信息显示面板
- 彩色游戏元素
- 胜利庆祝界面
- 游戏控制说明

## 高级功能

### 图形界面版本特色
- 🎨 彩色图形界面
- 📊 实时统计信息（移动次数、当前位置、目标位置）
- 🎮 直观的游戏控制
- 🏆 胜利庆祝动画
- 📖 内置游戏说明和图例
- 🔄 一键重新开始功能

### 迷宫生成算法
使用递归回溯算法确保：
- 每个迷宫都有唯一解
- 随机性保证每次游戏体验不同
- 算法效率高，生成速度快

## 故障排除

### SDL2相关问题
```bash
# 检查SDL2是否正确安装
make -f Makefile_gui check-sdl

# 如果编译失败，尝试重新安装依赖
./install_dependencies.sh
```

### 字体显示问题
如果图形版本中文字无法显示，可能是系统字体路径问题。程序会自动尝试以下字体路径：
- macOS: `/System/Library/Fonts/Arial.ttf`
- Linux: `/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf`

### 编译错误
```bash
# 确保安装了必要的开发工具
# Ubuntu/Debian:
sudo apt-get install build-essential

# macOS:
xcode-select --install
```

## 性能优化

- 游戏运行在60FPS
- 内存使用优化
- 快速迷宫生成算法
- 响应式用户输入处理

## 扩展建议

可以考虑添加的功能：
- 🎵 背景音乐和音效
- 🏅 最佳成绩记录
- 🎯 多种难度级别
- 🎨 主题和皮肤系统
- 🌐 多人游戏模式
- 💾 游戏存档功能