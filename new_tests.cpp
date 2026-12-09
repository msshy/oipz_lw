#define LR4_NO_MAIN
#include "lab4.cpp"

void require(bool ok) {
    if (!ok) throw std::runtime_error("Assertion failed.");
}
struct temp_file {
    const char* path;
    ~temp_file() noexcept { std::remove(path); }
};
void csv_mixed() {
    temp_file f{"lr4_test.csv"};
    std::istringstream in("4\n-1\n1\n1\n1\n");
    std::ostringstream out;
    require(run(in, out, f.path, true, true) == 0);
    std::ifstream file(f.path);
    std::ostringstream content; content << file.rdbuf();
    require(content.str() == "x,y\n-1,4\n0,12744\n1,18984\n");
    require(out.str().find("Count: 3\nMin y: 4\nMax y: 18984\n")
            != std::string::npos);
}
void summary_single() {
    std::istringstream in("5\n-3\n-3\n1\n0\n");
    std::ostringstream out;
    require(run(in, out, "unused.txt", false, true) == 0);
    require(out.str().find("Count: 1\nMin y: 36\nMax y: 36\n")
            != std::string::npos);
}
void csv_no_save() {
    temp_file f{"lr4_no_save.csv"}; std::remove(f.path);
    std::istringstream in("4\n0\n0\n1\n0\n");
    std::ostringstream out;
    require(run(in, out, f.path, true, false) == 0);
    require(!std::ifstream(f.path));
}
void csv_bad_path() {
    std::istringstream in("4\n0\n0\n1\n1\n");
    std::ostringstream out;
    try { run(in, out, ".", true, true); }
    catch (const std::runtime_error&) {
        require(out.str().find("Count:") == std::string::npos);
        return;
    }
    throw std::runtime_error("Expected file error.");
}
void options_valid() {
    char app[] = "lab4", csv[] = "--csv", path[] = "data.csv";
    char summary[] = "--summary";
    char* argv[] = {app, csv, path, summary};
    const options o = parse_options(4, argv);
    require(o.csv && o.summary && std::strcmp(o.path, path) == 0);
}
void options_missing_path() {
    char app[] = "lab4", csv[] = "--csv";
    char* argv[] = {app, csv};
    try { parse_options(2, argv); }
    catch (const std::invalid_argument&) { return; }
    throw std::runtime_error("Expected option error.");
}
void options_repeated() {
    char app[] = "lab4", summary[] = "--summary";
    char* argv[] = {app, summary, summary};
    try { parse_options(3, argv); }
    catch (const std::invalid_argument&) { return; }
    throw std::runtime_error("Expected option error.");
}
void stats_negative() {
    statistics s; s.add(-3); s.add(-5); s.add(-1);
    require(s.count == 3 && s.minimum == -5 && s.maximum == -1);
}
void csv_fraction() {
    temp_file f{"lr4_fraction.csv"};
    std::istringstream in("4\n0.5\n0.5\n1\n1\n");
    std::ostringstream out;
    require(run(in, out, f.path, true, false) == 0);
    std::ifstream file(f.path); std::string header, row;
    std::getline(file, header); std::getline(file, row);
    require(header == "x,y" && row == "0.5,15611.25");
}
int main() noexcept {
    struct test_case { const char* name; void (*test)(); };
    const test_case tests[] = {
        {"csv_mixed", csv_mixed}, {"summary_single", summary_single},
        {"csv_no_save", csv_no_save}, {"csv_bad_path", csv_bad_path},
        {"options_valid", options_valid}, {"options_missing_path", options_missing_path},
        {"options_repeated", options_repeated}, {"stats_negative", stats_negative},
        {"csv_fraction", csv_fraction}
    };
    int passed = 0, failed = 0;
    for (const auto& t : tests) {
        try { t.test(); ++passed; std::printf("PASS %s\n", t.name); }
        catch (...) { ++failed; std::printf("FAIL %s\n", t.name); }
    }
    std::printf("Passed: %d; failed: %d\n", passed, failed);
    return failed != 0;
}
