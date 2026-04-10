#include <gtest/gtest.h>
#include "timer.h"
#include <fstream>
#include <unistd.h>

using namespace ModuleBase;

// 测试 1: 启用和禁用功能
TEST(TimerTest, ToggleEnable) {
    timer::enable();
    timer::disable();
    timer::enable();
}

// 测试 2: 基础计时开始
TEST(TimerTest, BasicStart) {
    timer::enable();
    EXPECT_NO_THROW(timer::start()); 
    usleep(1000);
}

// 测试 3: 获取当前耗时print_until_now
TEST(TimerTest, CurrentTime) {
    timer::enable();
    timer::start();
    long double t = timer::print_until_now();
    EXPECT_GE(t, 0.0);
}

// 测试 4: 写入 JSON 文件 write_to_json
TEST(TimerTest, JsonOutput) {
    EXPECT_NO_THROW(timer::write_to_json("test.json"));
}

// 测试 5: 结束并输出 finish
TEST(TimerTest, FinishAndPrint) {
    timer::enable();
    timer::start();
    std::ofstream ofs("test.log");
    EXPECT_NO_THROW(timer::finish(ofs, true)); 
    ofs.close();
}

int main(int argc, char **argv) {
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
