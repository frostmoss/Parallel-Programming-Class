#!/bin/bash
set -e

echo "正在编译 timer_test..."

g++ -std=c++17 timer_test.cpp timer.cpp  \
    -I. -L/usr/local/lib \
    -lgtest -lgtest_main -lpthread \
    -o timer_test

echo "编译完成！正在运行测试..."
./timer_test
