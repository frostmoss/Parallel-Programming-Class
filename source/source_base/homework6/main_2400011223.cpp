#include "timer.h"
#include <iostream>
#include <fstream>
#include <cmath>
#include <vector>

using namespace ModuleBase;

// --- 辅助计算函数 ---

// 模拟耗时较长的计算
void slow_computation() {
    double result = 0;
    for (int i = 0; i < 1e7; ++i) {
        result += std::sin(i) * std::cos(i);
    }
}

// 模拟耗时较短的计算
void fast_computation() {
    double result = 0;
    for (int i = 0; i < 1e6; ++i) {
        result += std::sqrt(i);
    }
}

// 用于 Task 3 的嵌套函数
void inner_function() {
    timer::start("NestedClass", "InnerTask");
    fast_computation();
    timer::end("NestedClass", "InnerTask");
}

void outer_function() {
    timer::start("NestedClass", "OuterTask");
    for (int i = 0; i < 3; ++i) {
        inner_function();
    }
    timer::end("NestedClass", "OuterTask");
}

int main() {
    // 程序开始，初始化总计时
    timer::start();
    std::cout << ">>> Timer initialized and program started." << std::endl;

    // --- Task 1: Basic Timing ---
    std::cout << "\n[Task 1] Running basic timing..." << std::endl;
    timer::start("Basic", "SimpleLoop");
    slow_computation();
    timer::end("Basic", "SimpleLoop");
    std::cout << "Message: Basic timing complete." << std::endl;

    // --- Task 2: Multiple Timing Entries ---
    std::cout << "\n[Task 2] Running multiple timing entries..." << std::endl;
    timer::start("MathOps", "SlowFunc");
    slow_computation();
    timer::end("MathOps", "SlowFunc");

    timer::start("MathOps", "FastFunc");
    fast_computation();
    timer::end("MathOps", "FastFunc");
    std::cout << "Message: Multiple timings complete." << std::endl;

    // --- Task 3: Nested Timing ---
    std::cout << "\n[Task 3] Running nested timing..." << std::endl;
    outer_function();
    std::cout << "Message: Outer function with nested calls done." << std::endl;
    auto& datain = ModuleBase::timer::timer_pool["NestedClass"]["InnerTask"];
    std::cout <<"innertask" << std::endl;
    std::cout << "CPUtimecount: " << std::fixed << std::setprecision(6) 
          << datain.cpu_second << " s" << std::endl;
    std::cout << "calls: " << datain.calls << " times" << std::endl;
    auto& dataout = ModuleBase::timer::timer_pool["NestedClass"]["OuterTask"];
    std::cout <<"outertask" << std::endl;
    std::cout << "CPUtimecount: " << std::fixed << std::setprecision(6)
          << dataout.cpu_second << " s" << std::endl;
    std::cout << "calls: " << dataout.calls << " times" << std::endl;


    // --- Task 4: Print All Timings ---
    std::cout << "\n[Task 4] Writing all timings to file..." << std::endl;
    std::ofstream task4_ofs("4_all_timings.txt");
    if (task4_ofs.is_open()) {
	ModuleBase::timer::print_all(task4_ofs, false);
	task4_ofs.close();
        std::cout << "Message: Timings have been written to 4_all_timings.txt" << std::endl;
    }

    // --- Task 5: Write Timings to JSON ---
    std::cout << "\n[Task 5] Exporting to JSON..." << std::endl;
    timer::write_to_json("output.json");
    std::cout << "Message: JSON file 'output.json' has been created." << std::endl;

    // --- Task 6: Print Until Now ---
    std::cout << "\n[Task 6] Checking elapsed time..." << std::endl;
    long double elapsed = timer::print_until_now();
    std::cout << "Message: Time elapsed since start: " << (double)elapsed << " seconds." << std::endl;

    // --- Task 7: Enable/Disable Timer ---
    std::cout << "\n[Task 7] Testing Enable/Disable..." << std::endl;
    timer::disable();
    std::cout << "Status: Timer DISABLED." << std::endl;
    timer::start("DisabledTest", "ShouldNotShow");
    fast_computation();
    timer::end("DisabledTest", "ShouldNotShow"); //although we have these code ,it can't work due to the checking program of the function "timer::end" and "timer::start"

    timer::enable();
    std::cout << "Status: Timer ENABLED again." << std::endl;

    // --- Task 8: Finish Function ---
    std::cout << "\n[Task 8] Finalizing and printing to file..." << std::endl;
    std::ofstream final_ofs("final_report.txt");
    timer::finish(final_ofs, true, true);
    final_ofs.close();
    std::cout << "Message: Final timings written to final_report.txt" << std::endl;

    // --- Task 9: Repeated Timing ---
    std::cout << "\n[Task 9] Running repeated timings..." << std::endl;
    for (int i = 0; i < 5; ++i) {
        timer::start("Repeated", "CallLoop");
        fast_computation();
        timer::end("Repeated", "CallLoop");
    }
    std::cout << "Message: All 5 repeated timings complete." << std::endl;

    // --- Task 10: Comprehensive Timing ---
    std::cout << "\n[Task 10] Running enhanced comprehensive tasks..." << std::endl;

    // --- 类别 1: LinearAlgebra (线性代数相关) ---
    // 任务 A: 向量点积运算
    timer::start("LinearAlgebra", "VectorDotProduct");
    double dot_product = 0;
    for (int i = 0; i < 2e7; ++i) {
        dot_product += std::sin(i) * std::cos(i); 
    }
    timer::end("LinearAlgebra", "VectorDotProduct");

    // 任务 B: 模拟矩阵求踪 (Matrix Trace)
    timer::start("LinearAlgebra", "MatrixTrace");
    double trace = 0;
    for (int i = 0; i < 1e7; ++i) {
        trace += std::sqrt(static_cast<double>(i));
    }
    timer::end("LinearAlgebra", "MatrixTrace");


    // --- 类别 2: NumberTheory (数论与级数相关) ---
    // 任务 A: 莱布尼茨级数估算 Pi
    timer::start("NumberTheory", "PiSeries");
    double pi_estimate = 0;
    for (int i = 1; i < 1e7; ++i) {
        pi_estimate += (i % 2 == 0 ? -1.0 : 1.0) / (2.0 * i - 1.0);
    }
    timer::end("NumberTheory", "PiSeries");

    // 任务 B: 模拟素数筛选逻辑 (简单循环版)
    timer::start("NumberTheory", "PrimeSimulation");
    long long sum_primes = 0;
    for (int i = 2; i < 5e5; ++i) {
        bool is_prime = true;
        for (int j = 2; j * j <= i; ++j) {
            if (i % j == 0) { is_prime = false; break; }
        }
        if (is_prime) sum_primes += i;
    }
    timer::end("NumberTheory", "PrimeSimulation");


    // --- 类别 3: SpecialFunctions (特殊函数相关) ---
    // 任务 A: 指数增长模拟
    timer::start("SpecialFunctions", "ExpGrowth");
    double exp_sum = 0;
    for (int i = 0; i < 5e6; ++i) {
        exp_sum += std::exp(-static_cast<double>(i) / 1e6);
    }
    timer::end("SpecialFunctions", "ExpGrowth");

    // 任务 B: 对数统计
    timer::start("SpecialFunctions", "LogStatistics");
    double log_sum = 0;
    for (int i = 1; i < 5e6; ++i) {
        log_sum += std::log(static_cast<double>(i));
    }
    timer::end("SpecialFunctions", "LogStatistics");


    std::cout << "\n--- FINAL COMPREHENSIVE REPORT ---" << std::endl;
    // 确保在最后输出前 timer 是 enable 的
    timer::enable();
    std::ofstream null_ofs; 
    timer::print_all(null_ofs, true);
    return 0;
}
