#!/bin/bash

echo "迷宫游戏 - 依赖安装脚本"
echo "========================="

# 检测操作系统
if [[ "$OSTYPE" == "darwin"* ]]; then
    echo "检测到 macOS 系统"
    
    # 检查是否安装了 Homebrew
    if ! command -v brew &> /dev/null; then
        echo "未找到 Homebrew，正在安装..."
        /bin/bash -c "$(curl -fsSL https://raw.githubusercontent.com/Homebrew/install/HEAD/install.sh)"
    fi
    
    echo "正在安装 SDL2 和 SDL2_ttf..."
    brew install sdl2 sdl2_ttf
    
elif [[ "$OSTYPE" == "linux-gnu"* ]]; then
    echo "检测到 Linux 系统"
    
    # 检测发行版
    if command -v apt-get &> /dev/null; then
        echo "检测到 Debian/Ubuntu 系统"
        echo "正在更新包列表..."
        sudo apt-get update
        echo "正在安装 SDL2 开发库..."
        sudo apt-get install -y libsdl2-dev libsdl2-ttf-dev build-essential
        
    elif command -v yum &> /dev/null; then
        echo "检测到 RedHat/CentOS 系统"
        echo "正在安装 SDL2 开发库..."
        sudo yum install -y SDL2-devel SDL2_ttf-devel gcc
        
    elif command -v pacman &> /dev/null; then
        echo "检测到 Arch Linux 系统"
        echo "正在安装 SDL2 开发库..."
        sudo pacman -S sdl2 sdl2_ttf gcc
        
    else
        echo "未识别的 Linux 发行版，请手动安装 SDL2 和 SDL2_ttf 开发库"
        exit 1
    fi
    
else
    echo "不支持的操作系统: $OSTYPE"
    echo "请手动安装 SDL2 和 SDL2_ttf 开发库"
    exit 1
fi

echo ""
echo "依赖安装完成！"
echo ""
echo "现在你可以编译和运行游戏："
echo "  make -f Makefile_gui advanced    # 编译高级GUI版本"
echo "  make -f Makefile_gui run         # 运行游戏"
echo ""
echo "或者编译所有版本："
echo "  make -f Makefile_gui all         # 编译所有版本"