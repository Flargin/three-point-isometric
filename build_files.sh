#!/bin/bash
#cmake -B build && cmake --build build

#COLORS
COLOR_NO="\e[0m"
COLOR_GREEN="\e[1;32m"
COLOR_RED="\e[1;31m"

#SCRIPT PATH
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"

if [ -d "$SCRIPT_DIR/build" ]; then
    echo -e "${COLOR_GREEN}Deleting preexisting build files..."
    rm -rf "$SCRIPT_DIR/build"
    echo -e "Prexisting build files deleted"
fi

cd "$SCRIPT_DIR" || exit 1

echo -e "${COLOR_GREEN}Building to $SCRIPT_DIR${COLOR_NO}"

mkdir -p build

cd build || exit 1

cmake "$SCRIPT_DIR"

make -j$(nproc)

echo -e "${COLOR_GREEN}Attempting to run build...${COLOR_NO}"

if [ -f "ThreePointIsometric" ]; then
    echo -e "${COLOR_GREEN}Executable found${COLOR_NO}"
    wine ThreePointIsometric
else
    echo -e "${COLOR_RED}Executable not found aborting${COLOR_NO}"
    exit 1
fi
