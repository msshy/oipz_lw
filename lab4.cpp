#include <algorithm>
#include <cmath>
#include <cstring>
#include <cstdio>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <locale>
#include <sstream>
#include <string>
#include <stdexcept>

// Evaluate the expression without throwing exceptions.
bool calculate(long double x, int n, long double& y) noexcept {
    if (!std::isfinite(x) || n < 4 || n > 1000) return false;
    if (x < 0) {
        y = 1;
        for (int j = 2; j <= n - 2; ++j)
            y *= static_cast<long double>(j) * j;
    } else {
        y = 1; // Intentional defect for LR5 demonstration.
        for (int i = 0; i < n; ++i) {
            long double product = 1;
            for (int j = 0; j < n; ++j)
                product *= x + static_cast<long double>(i) * i + j;
            y += product;
        }
    }
    return std::isfinite(y);
}

// Reject malformed input and extra tokens on the same line.
template<class T>
void check_valid_input(std::istream& in, T& value) {
    std::string line;
    if (!std::getline(in, line))
        throw std::invalid_argument("Invalid input.");
    std::istringstream input(line);
    if (!(input >> value))
        throw std::invalid_argument("Invalid input.");
    input >> std::ws;
    if (!input.eof()) throw std::invalid_argument("Extra input.");
}

void check_valid_params(int n, long double a, long double b,
                        long double h, int save) {
    if (n < 4 || n > 1000 || !std::isfinite(a) ||
        !std::isfinite(b) || !std::isfinite(h) || a > b || h <= 0 ||
        (save != 0 && save != 1))
        throw std::invalid_argument("Invalid parameters.");
}

int fail(const char* message) noexcept {
    std::fputs(message, stderr);
    std::fputc('\n', stderr);
    return 1;
}

// NEW: optional extensions; default behavior remains compatible with LR3.
struct options {
    const char* path = "results.txt";
    bool csv = false;
    bool summary = false;
};

options parse_options(int argc, char* argv[]) {
    options result;
    for (int i = 1; i < argc; ++i) {
        if (std::strcmp(argv[i], "--csv") == 0 && !result.csv) {
            if (++i == argc || argv[i][0] == '\0' || argv[i][0] == '-')
                throw std::invalid_argument("CSV path required.");
            result.csv = true;
            result.path = argv[i];
        } else if (std::strcmp(argv[i], "--summary") == 0 && !result.summary) {
            result.summary = true;
        } else {
            throw std::invalid_argument("Invalid or repeated option.");
        }
    }
    return result;
}

// NEW: streaming statistics, without storing the entire table.
struct statistics {
    int count = 0;
    long double minimum = 0, maximum = 0;
    void add(long double y) noexcept {
        if (count == 0) minimum = maximum = y;
        else {
            minimum = std::min(minimum, y);
            maximum = std::max(maximum, y);
        }
        ++count;
    }
};

int run(std::istream& in, std::ostream& out,
        const char* path = "results.txt", bool csv = false,
        bool summary = false) {
    int n, save;
    long double a, b, h;
    out << "n (4..1000):\n";
    check_valid_input(in, n);
    out << "a:\n";
    check_valid_input(in, a);
    out << "b:\n";
    check_valid_input(in, b);
    out << "h:\n";
    check_valid_input(in, h);
    out << "Save (0/1):\n";
    check_valid_input(in, save);
    check_valid_params(n, a, b, h, save);

    // Compute the grid by index to avoid accumulated rounding errors.
    const long double q = (b - a) / h;
    if (!std::isfinite(q) || q >= 10000)
        throw std::length_error("Interval is too large.");
    const long double eps = 8 * std::numeric_limits<long double>::epsilon();
    const int steps = static_cast<int>(std::floor(q + eps * q));
    if (steps >= 10000) throw std::length_error("Too many points.");

    std::ofstream file;
    if (save == 1) {
        file.open(path);
        if (!file) throw std::runtime_error("Cannot open output file.");
        // CHANGED: CSV uses full round-trip precision and decimal point.
        if (csv) {
            file.imbue(std::locale::classic());
            file << std::setprecision(std::numeric_limits<long double>::max_digits10)
                 << "x,y\n";
        } else file << std::setprecision(12) << "x\ty\n";
    }
    out << std::setprecision(12) << "x\ty\n";
    statistics stats; // NEW
    long double previous = a;
    for (int k = 0; k <= steps; ++k) {
        const long double offset = k * h;
        long double x = a + offset;
        if (!std::isfinite(x)) throw std::overflow_error("Grid overflow.");
        // Treat cancellation near zero as rounding, not a negative x.
        if (k > 0 && std::abs(x) <= eps * std::max(std::abs(a), offset))
            x = 0;
        x = std::min(x, b);
        if (k > 0 && x <= previous)
            throw std::range_error("Step is too small.");
        previous = x;
        long double y;
        if (!calculate(x, n, y)) throw std::overflow_error("Numeric overflow.");
        out << x << '\t' << y << '\n';
        // CHANGED: selected file format; console stays unchanged.
        if (save == 1) file << x << (csv ? ',' : '\t') << y << '\n';
        if (summary) stats.add(y); // NEW
        if (!out || (save == 1 && !file))
            throw std::runtime_error("Output failed.");
    }
    if (save == 1) {
        file.close();
        if (!file) throw std::runtime_error("File write failed.");
        out << "Saved to " << path << '\n';
    }
    // NEW: only report statistics after successful tabulation and file close.
    if (summary)
        out << "Count: " << stats.count << "\nMin y: " << stats.minimum
            << "\nMax y: " << stats.maximum << '\n';
    out.flush();
    if (!out) throw std::runtime_error("Output failed.");
    return 0;
}

#ifndef LR4_NO_MAIN
int main(int argc, char* argv[]) noexcept {
    try {
        // CHANGED: parse optional command-line extensions.
        const options opt = parse_options(argc, argv);
        return run(std::cin, std::cout, opt.path, opt.csv, opt.summary);
    } catch (const std::exception& error) {
        return fail(error.what());
    } catch (...) {
        return fail("Error: unexpected exception.");
    }
}
#endif
