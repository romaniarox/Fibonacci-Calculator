#!/bin/bash

# Step 1: Compile C Bridge
echo "Step 1: Compiling C GUI Bridge..."
gcc -c src_folder/gui_bridge.c -o gui_bridge.o $(pkg-config --cflags gtk4)

# Step 2: Compile Zig Logic & Link
echo "Step 2: Compiling Zig Logic & Linking..."
zig build-exe src_folder/main.zig gui_bridge.o \
    $(pkg-config --cflags --libs gtk4 graphene-1.0) \
    -lc \
    --name fib_gui

if [ $? -eq 0 ]; then
    echo "Build Successful! Launching Calculator..."
    ./fib_gui.exe
else
    echo "Error: Build failed."
fi