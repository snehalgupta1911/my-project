#!/bin/bash
# ----------------------------------------------------
# Shell script to compile and run the COL106long.cpp code
# ----------------------------------------------------

# Step 1: Compile the C++ program
g++ -std=c++17 -O2 COL106long.cpp -o fs
if [ $? -ne 0 ]; then
    echo "Compilation failed!"
    exit 1
fi

# Step 2: Run the program
# If an input file is provided, redirect it
if [ $# -eq 1 ]; then
    echo "Running with input from $1 ..."
    ./fs < "$1"
else
    echo "Running interactively (type commands, press Ctrl+D to exit) ..."
    ./fs
fi
