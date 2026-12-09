#define LR4_NO_MAIN
#include "lab4.cpp"
#ifdef LR3_NATIVE_TESTS
#include "CppUnitTest.h"
#endif

// A failed assertion must be observable in both test runners.
void require(bool condition) {
#ifdef LR3_NATIVE_TESTS
    Microsoft::VisualStudio::CppUnitTestFramework::Assert::IsTrue(condition);
#else
    if (!condition) throw std::runtime_error("Assertion failed.");
#endif
}

template<class E, class F>
void expect_throw(F operation) {
    try { operation(); }
    catch (const E&) { return; }
    throw std::runtime_error("Expected exception was not thrown.");
}

void value(long double x, int n, long double expected) {
    long double actual;
    require(calculate(x, n, actual));
    require(actual == expected); // Exact binary-representable cases.
}

template<class T>
void invalid_input(const char* text) {
    std::istringstream in(text); T result;
    expect_throw<std::invalid_argument>([&] {
        check_valid_input(in, result);
    });
}

void invalid_params(int n, long double a, long double b,
                    long double h, int save) {
    expect_throw<std::invalid_argument>([&] {
        check_valid_params(n, a, b, h, save);
    });
}

void calculate_negative_4() {
    value(-1, 4, 4);
}

void calculate_negative_5() {
    value(-3, 5, 36);
}

void calculate_zero() {
#ifdef LR3_BAD_EXPECTATION
    value(0, 4, 0);
#else
    value(0, 4, 12744);
#endif
}

void calculate_positive() {
    value(1, 4, 18984);
}

void calculate_fraction() {
    value(0.5L, 4, 15611.25L);
}

void calculate_invalid_n() {
    long double y;
    require(!calculate(0, 3, y));
}

void calculate_nonfinite() {
    long double y;
    require(!calculate(std::numeric_limits<long double>::infinity(), 4, y));
}

void calculate_overflow() {
    long double y;
    require(!calculate(std::numeric_limits<long double>::max(), 4, y));
}

void input_integer() {
    std::istringstream in("4  "); int n;
    check_valid_input(in, n); require(n == 4);
}

void input_real() {
    std::istringstream in("0.5"); long double x;
    check_valid_input(in, x); require(x == 0.5L);
}

void input_symbol() {
    invalid_input<int>("abc");
}

void input_fractional_n() {
    invalid_input<int>("4.5");
}

void input_extra() {
    invalid_input<long double>("1 2");
}

void input_eof() {
    invalid_input<int>("");
}

void params_valid() {
    check_valid_params(4, -2, 2, 1, 0);
    check_valid_params(1000, 0, 0, 1, 1);
}

void params_low_n() {
    invalid_params(3, 0, 1, 1, 0);
}

void params_high_n() {
    invalid_params(1001, 0, 1, 1, 0);
}

void params_reverse() {
    invalid_params(4, 2, 1, 1, 0);
}

void params_zero_step() {
    invalid_params(4, 0, 1, 0, 0);
}

void params_negative_step() {
    invalid_params(4, 0, 1, -1, 0);
}

void params_bad_save() {
    invalid_params(4, 0, 1, 1, 2);
}

void params_nan() {
    invalid_params(4, std::numeric_limits<long double>::quiet_NaN(),
                   1, 1, 0);
}

void run_mixed() {
    std::istringstream in("4\n-2\n2\n1\n0\n");
    std::ostringstream out;
    require(run(in, out) == 0);
    require(out.str().find("-2\t4\n-1\t4\n0\t12744\n"
                           "1\t18984\n2\t27528\n") != std::string::npos);
}

void run_limit() {
    std::istringstream in("4\n0\n10000\n1\n0\n");
    std::ostringstream out;
    expect_throw<std::length_error>([&] { run(in, out); });
}

void run_save() {
    const char* path = "lr3_test_results.txt";
    std::istringstream in("4\n0\n1\n1\n1\n");
    std::ostringstream out;
    require(run(in, out, path) == 0);
    std::ifstream file(path);
    std::string header, first, second;
    std::getline(file, header); std::getline(file, first);
    std::getline(file, second); file.close();
    std::remove(path);
    require(header == "x\ty" && first == "0\t12744" &&
            second == "1\t18984");
}

void run_bad_file() {
    std::istringstream in("4\n0\n1\n1\n1\n");
    std::ostringstream out;
    expect_throw<std::runtime_error>([&] { run(in, out, "."); });
}

void run_bad_stream() {
    std::istringstream in("4\n0\n1\n1\n0\n");
    std::ostringstream out; out.setstate(std::ios::badbit);
    expect_throw<std::runtime_error>([&] { run(in, out); });
}

#ifdef LR3_NATIVE_TESTS
using namespace Microsoft::VisualStudio::CppUnitTestFramework;
TEST_CLASS(Lab3Tests) {
public:
    TEST_METHOD(calculate_negative_4) { ::calculate_negative_4(); }
    TEST_METHOD(calculate_negative_5) { ::calculate_negative_5(); }
    TEST_METHOD(calculate_zero) { ::calculate_zero(); }
    TEST_METHOD(calculate_positive) { ::calculate_positive(); }
    TEST_METHOD(calculate_fraction) { ::calculate_fraction(); }
    TEST_METHOD(calculate_invalid_n) { ::calculate_invalid_n(); }
    TEST_METHOD(calculate_nonfinite) { ::calculate_nonfinite(); }
    TEST_METHOD(calculate_overflow) { ::calculate_overflow(); }
    TEST_METHOD(input_integer) { ::input_integer(); }
    TEST_METHOD(input_real) { ::input_real(); }
    TEST_METHOD(input_symbol) { ::input_symbol(); }
    TEST_METHOD(input_fractional_n) { ::input_fractional_n(); }
    TEST_METHOD(input_extra) { ::input_extra(); }
    TEST_METHOD(input_eof) { ::input_eof(); }
    TEST_METHOD(params_valid) { ::params_valid(); }
    TEST_METHOD(params_low_n) { ::params_low_n(); }
    TEST_METHOD(params_high_n) { ::params_high_n(); }
    TEST_METHOD(params_reverse) { ::params_reverse(); }
    TEST_METHOD(params_zero_step) { ::params_zero_step(); }
    TEST_METHOD(params_negative_step) { ::params_negative_step(); }
    TEST_METHOD(params_bad_save) { ::params_bad_save(); }
    TEST_METHOD(params_nan) { ::params_nan(); }
    TEST_METHOD(run_mixed) { ::run_mixed(); }
    TEST_METHOD(run_limit) { ::run_limit(); }
    TEST_METHOD(run_save) { ::run_save(); }
    TEST_METHOD(run_bad_file) { ::run_bad_file(); }
    TEST_METHOD(run_bad_stream) { ::run_bad_stream(); }
};
#else
int main() noexcept {
    struct test_case { const char* name; void (*test)(); };
    const test_case tests[] = {
        {"calculate_negative_4", calculate_negative_4},
        {"calculate_negative_5", calculate_negative_5},
        {"calculate_zero", calculate_zero},
        {"calculate_positive", calculate_positive},
        {"calculate_fraction", calculate_fraction},
        {"calculate_invalid_n", calculate_invalid_n},
        {"calculate_nonfinite", calculate_nonfinite},
        {"calculate_overflow", calculate_overflow},
        {"input_integer", input_integer},
        {"input_real", input_real},
        {"input_symbol", input_symbol},
        {"input_fractional_n", input_fractional_n},
        {"input_extra", input_extra},
        {"input_eof", input_eof},
        {"params_valid", params_valid},
        {"params_low_n", params_low_n},
        {"params_high_n", params_high_n},
        {"params_reverse", params_reverse},
        {"params_zero_step", params_zero_step},
        {"params_negative_step", params_negative_step},
        {"params_bad_save", params_bad_save},
        {"params_nan", params_nan},
        {"run_mixed", run_mixed},
        {"run_limit", run_limit},
        {"run_save", run_save},
        {"run_bad_file", run_bad_file},
        {"run_bad_stream", run_bad_stream},
    };
    int passed = 0, failed = 0;
    for (const auto& test : tests) {
        try {
            test.test();
            ++passed;
            std::printf("PASS %s\n", test.name);
        } catch (const std::exception& error) {
            ++failed;
            std::printf("FAIL %s: %s\n", test.name, error.what());
        } catch (...) {
            ++failed;
            std::printf("FAIL %s: unknown exception\n", test.name);
        }
    }
    std::printf("Passed: %d; failed: %d\n", passed, failed);
    return failed == 0 ? 0 : 1;
}
#endif
