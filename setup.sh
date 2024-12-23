#!/bin/bash

echo "Updating and installing submodules and libraries."

# Check if Catch2 is installed
if ! dpkg -s catch2 >/dev/null 2>&1; then
    echo "\e[31mFATAL: Catch2 is not installed. Please run 'sudo apt install catch2' to install it."
    exit 1
fi

# Check if Ninja is installed
if ! command -v ninja &>/dev/null; then
    echo "\e[31mFATAL: This project depends on Ninja for building. Please run 'sudo apt install ninja-build' to install it."
    exit 1
else
    # Create a Ninja directory if it does not exist
    if [ ! -d "ninja" ]; then
        mkdir ninja
        echo "\033[0;32mCreated 'ninja' directory."
    else
        echo "\033[0;33m'Ninja' directory already exists."
    fi
fi

git submodule update --init --recursive

echo "\033[0;32mProject successfully set up."
