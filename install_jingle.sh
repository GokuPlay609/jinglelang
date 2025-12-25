#!/bin/bash
echo "🎅 Installing Jingle Language..."
if command -v pacman &> /dev/null; then
    sudo pacman -S --noconfirm gcc make imagemagick sdl2
elif command -v apt-get &> /dev/null; then
    sudo apt-get install -y build-essential imagemagick libsdl2-dev
fi

echo "🎁 Building Source..."
make

echo "🎄 Jingle is ready! Run './jingle' to start the Sleigh Dashboard."
