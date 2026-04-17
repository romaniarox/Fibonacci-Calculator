#!/bin/bash
echo "Starting build..."

# Navigate into src_folder and compile
gcc src_folder/*.c -o fib_calc.exe \
    -std=c11 \
    -DGLIB_VERSION_MIN_REQUIRED=GLIB_VERSION_2_44 \
    $(pkg-config --cflags --libs gtk+-3.0)

if [ $? -eq 0 ]; then
    echo "Build Successful! Run it with ./fib_calc.exe"
else
    echo "Build Failed."
fi