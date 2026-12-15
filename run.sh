#!/usr/bin/env sh
set -e
g++ -std=c++17 -Wall -Wextra -Wpedantic main.cpp -o restaurant
./restaurant
