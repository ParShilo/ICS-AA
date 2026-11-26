#include "count_ones.hpp"

#include <cassert>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

namespace
{

struct TestCase
{
    std::string description;
    std::string input;
    int expected;
    bool has_tail;
    int expected_tail_first;
};

int run_algo(int (*fn)(), const std::string &input, bool check_tail, int expected_tail_first)
{
    std::istringstream iss(input);
    std::streambuf *orig_buf = std::cin.rdbuf(iss.rdbuf());
    std::cin.clear();

    int result = fn();

    if (check_tail)
    {
        int next_val = -1;
        assert(static_cast<bool>(iss >> next_val));
        assert(next_val == expected_tail_first);
    }

    std::cin.clear();
    std::cin.rdbuf(orig_buf);
    return result;
}

} // namespace

int main()
{
    const std::vector<TestCase> tests = {
        {"Только два нуля подряд (пустая последовательность)", "0\n0\n", 0, false, 0},
        {"Пример из условия с игнорированием хвоста", "1\n0\n1\n0\n0\n1\n", 2, true, 1},
        {"Одна единица перед двумя нулями", "1\n0\n0\n", 1, false, 0},
        {"Последовательность без единиц", "2\n3\n42\n0\n0\n", 0, false, 0},
        {"Одиночный ноль в начале перед единицей", "0\n1\n0\n0\n", 1, false, 0},
        {"Последовательность только из единиц", "1\n1\n1\n1\n1\n0\n0\n", 5, false, 0},
        {"Чередование одиночных нулей и единиц", "0\n1\n0\n1\n0\n1\n0\n0\n", 3, false, 0},
        {"Три нуля подряд и единицы после них", "1\n0\n0\n0\n1\n1\n", 1, true, 0},
        {"Смешанная последовательность с большими числами", "2147483647\n1\n0\n100000\n1\n0\n0\n1\n", 2, true, 1},
        {"Ввод без завершающего перевода строки", "1\n0\n0", 1, false, 0},
    };

    for (size_t i = 0; i < tests.size(); ++i)
    {
        const auto &tc = tests[i];
        int res_nonrec = run_algo(count_ones_nonrec, tc.input, tc.has_tail, tc.expected_tail_first);
        int res_rec = run_algo(count_ones_rec, tc.input, tc.has_tail, tc.expected_tail_first);

        assert(res_nonrec == tc.expected);
        assert(res_rec == tc.expected);
        assert(res_nonrec == res_rec);

        std::cout << "[OK] Тест " << (i + 1) << ": " << tc.description
                  << " -> " << res_nonrec << '\n';
    }

    std::cout << "Все " << tests.size() << " тестов успешно пройдены.\n";
    return 0;
}