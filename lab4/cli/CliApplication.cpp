#include "CliApplication.h"

#include <cctype>
#include <cstddef>
#include <functional>
#include <iterator>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

#include "generic/algorithms/BubbleSort.h"
#include "generic/algorithms/PatienceSort.h"

namespace generic::cli {
namespace {

constexpr int kAlgorithmBubble = 1;
constexpr int kAlgorithmPatience = 2;
constexpr int kSortByName = 1;
constexpr int kSortByScore = 2;
constexpr std::size_t kMaxArraySize = 64;

std::string trim(const std::string& value) {
    std::size_t begin = 0;
    while (begin < value.size() && std::isspace(static_cast<unsigned char>(value[begin])) != 0) {
        ++begin;
    }
    std::size_t end = value.size();
    while (end > begin && std::isspace(static_cast<unsigned char>(value[end - 1])) != 0) {
        --end;
    }
    return value.substr(begin, end - begin);
}

void printIntegers(std::ostream& output, const int* values, std::size_t count) {
    for (std::size_t index = 0; index < count; ++index) {
        if (index > 0) {
            output << ", ";
        }
        output << values[index];
    }
    output << '\n';
}

void printStrings(std::ostream& output, const std::vector<std::string>& values) {
    for (std::size_t index = 0; index < values.size(); ++index) {
        if (index > 0) {
            output << ", ";
        }
        output << values[index];
    }
    output << '\n';
}

void printRecordList(std::ostream& output, const std::vector<SortableRecord>& records) {
    for (std::size_t index = 0; index < records.size(); ++index) {
        if (index > 0) {
            output << "; ";
        }
        output << records[index];
    }
    output << '\n';
}

void sortRecordList(std::vector<SortableRecord>& records, int algorithm, int criterion) {
    if (criterion == kSortByName) {
        if (algorithm == kAlgorithmBubble) {
            bubbleSort(records);
        } else {
            patienceSort(records);
        }
        return;
    }
    const auto byScore = [](const SortableRecord& left, const SortableRecord& right) {
        return left.score() < right.score();
    };
    if (algorithm == kAlgorithmBubble) {
        bubbleSort(records, byScore);
    } else {
        patienceSort(records, byScore);
    }
}

std::vector<SortableRecord> sampleRecords() {
    return {SortableRecord("Gamma", 70), SortableRecord("Beta", 90),
            SortableRecord("Alpha", 80)};
}

std::size_t parseIntegerList(const std::string& text, int* values) {
    std::istringstream parser(text);
    std::size_t count = 0;
    int value = 0;
    while (parser >> value) {
        if (count >= kMaxArraySize) {
            throw std::invalid_argument("Слишком много чисел для массива");
        }
        values[count] = value;
        ++count;
    }
    if (!parser.eof()) {
        throw std::invalid_argument("Некорректный список целых чисел");
    }
    if (count == 0) {
        throw std::invalid_argument("Список чисел не должен быть пустым");
    }
    return count;
}

std::vector<std::string> parseStringList(const std::string& text) {
    std::istringstream parser(text);
    std::vector<std::string> values;
    std::string value;
    while (parser >> value) {
        values.push_back(value);
    }
    if (values.empty()) {
        throw std::invalid_argument("Список строк не должен быть пустым");
    }
    return values;
}

void runBuiltInSortingDemo(std::ostream& output) {
    int bubbleArray[] = {5, -1, 3, 3, 0};
    bubbleSort(bubbleArray);
    output << "Bubble sort, массив целых: ";
    printIntegers(output, bubbleArray, std::size(bubbleArray));

    int patienceArray[] = {4, 1, 3, 2};
    patienceSort(patienceArray);
    output << "Patience sorting, массив целых: ";
    printIntegers(output, patienceArray, std::size(patienceArray));

    std::vector<std::string> bubbleWords = {"pear", "apple", "orange"};
    bubbleSort(bubbleWords);
    output << "Bubble sort, вектор строк: ";
    printStrings(output, bubbleWords);

    std::vector<std::string> patienceWords = {"pear", "apple", "orange"};
    patienceSort(patienceWords, std::greater<>());
    output << "Patience sorting, вектор строк (убывание): ";
    printStrings(output, patienceWords);
}

void runRecordSortingDemo(std::ostream& output, const std::vector<SortableRecord>& records) {
    std::vector<SortableRecord> bubbleRecords = records;
    sortRecordList(bubbleRecords, kAlgorithmBubble, kSortByScore);
    output << "Bubble sort, записи по баллу: ";
    printRecordList(output, bubbleRecords);

    std::vector<SortableRecord> patienceRecords = records;
    sortRecordList(patienceRecords, kAlgorithmPatience, kSortByName);
    output << "Patience sorting, записи по имени: ";
    printRecordList(output, patienceRecords);
}

} // namespace

CliApplication::CliApplication(std::istream& input, std::ostream& output)
    : input_(input), output_(output), records_(sampleRecords()) {}

int CliApplication::run() {
    output_ << "==========================================\n"
            << " Лабораторная работа №4 (вариант 1)\n"
            << "==========================================\n";
    while (!inputClosed_) {
        printMainMenu();
        try {
            const int choice = promptInt("Выбор", 0);
            if (choice == 1) {
                runSortingMenu();
            } else if (choice == 0) {
                output_ << "До свидания!\n";
                return 0;
            } else {
                output_ << "Неизвестный пункт меню.\n";
            }
        } catch (const std::exception& error) {
            output_ << "Ошибка: " << error.what() << '\n';
        }
    }
    return 0;
}

void CliApplication::printMainMenu() const {
    output_ << "\nГлавное меню:\n"
            << "  1. Сортировка\n"
            << "  0. Выход\n";
}

void CliApplication::runSortingMenu() {
    while (!inputClosed_) {
        output_ << "\n--- Сортировка ---\n"
                << "  1. Сортировать массив целых\n"
                << "  2. Сортировать вектор строк\n"
                << "  3. Сортировать записи SortableRecord\n"
                << "  4. Добавить запись\n"
                << "  5. Показать записи\n"
                << "  6. Очистить записи\n"
                << "  7. Демонстрация всех вариантов\n"
                << "  0. Назад\n";
        try {
            const int choice = promptInt("Выбор", 0);
            if (choice == 0) {
                return;
            }
            switch (choice) {
                case 1:
                    sortIntegerArray();
                    break;
                case 2:
                    sortStringVector();
                    break;
                case 3:
                    sortRecords();
                    break;
                case 4:
                    addRecord();
                    break;
                case 5:
                    showRecords();
                    break;
                case 6:
                    clearRecords();
                    break;
                case 7:
                    runSortingDemo();
                    break;
                default:
                    output_ << "Неизвестный пункт меню.\n";
                    break;
            }
        } catch (const std::exception& error) {
            output_ << "Ошибка: " << error.what() << '\n';
        }
    }
}

void CliApplication::sortIntegerArray() {
    const int algorithm = promptAlgorithm();
    const std::string text = promptLine("Введите целые числа через пробел", "");
    int values[kMaxArraySize];
    const std::size_t count = parseIntegerList(text, values);

    output_ << "До: ";
    printIntegers(output_, values, count);
    if (algorithm == kAlgorithmBubble) {
        bubbleSort(values, values + count);
    } else {
        patienceSort(values, values + count);
    }
    output_ << "После: ";
    printIntegers(output_, values, count);
}

void CliApplication::sortStringVector() {
    const int algorithm = promptAlgorithm();
    const std::string text = promptLine("Введите строки через пробел", "");
    std::vector<std::string> values = parseStringList(text);

    output_ << "До: ";
    printStrings(output_, values);
    if (algorithm == kAlgorithmBubble) {
        bubbleSort(values);
    } else {
        patienceSort(values);
    }
    output_ << "После: ";
    printStrings(output_, values);
}

void CliApplication::sortRecords() {
    if (records_.empty()) {
        throw std::invalid_argument("Список записей пуст; добавьте записи");
    }
    const int algorithm = promptAlgorithm();
    const int criterion = promptSortCriterion();
    std::vector<SortableRecord> sorted = records_;

    output_ << "До: ";
    printRecordList(output_, sorted);
    sortRecordList(sorted, algorithm, criterion);
    output_ << "После: ";
    printRecordList(output_, sorted);
}

void CliApplication::showRecords() const {
    if (records_.empty()) {
        output_ << "Список записей пуст.\n";
        return;
    }
    output_ << "Записи:\n";
    for (std::size_t index = 0; index < records_.size(); ++index) {
        output_ << "  " << index + 1 << ". " << records_[index] << '\n';
    }
}

void CliApplication::addRecord() {
    const std::string name = promptLine("Имя записи", "");
    if (name.empty()) {
        throw std::invalid_argument("Имя записи не должно быть пустым");
    }
    const int score = promptInt("Балл", 0);
    records_.emplace_back(name, score);
    output_ << "Запись добавлена.\n";
}

void CliApplication::clearRecords() {
    records_.clear();
    output_ << "Список записей очищен.\n";
}

void CliApplication::runSortingDemo() {
    runBuiltInSortingDemo(output_);
    runRecordSortingDemo(output_, records_);
}

int CliApplication::promptAlgorithm() {
    const int choice = promptInt("Алгоритм (1 - Bubble, 2 - Patience)", kAlgorithmBubble);
    if (choice != kAlgorithmBubble && choice != kAlgorithmPatience) {
        throw std::invalid_argument("Неизвестный алгоритм сортировки");
    }
    return choice;
}

int CliApplication::promptSortCriterion() {
    const int choice = promptInt("Критерий (1 - имя, 2 - балл)", kSortByName);
    if (choice != kSortByName && choice != kSortByScore) {
        throw std::invalid_argument("Неизвестный критерий сортировки");
    }
    return choice;
}

std::string CliApplication::promptLine(const std::string& label, const std::string& defaultValue) {
    output_ << label;
    if (!defaultValue.empty()) {
        output_ << " [" << defaultValue << "]";
    }
    output_ << ": " << std::flush;
    std::string line;
    if (!std::getline(input_, line)) {
        inputClosed_ = true;
        return defaultValue;
    }
    line = trim(line);
    return line.empty() ? defaultValue : line;
}

int CliApplication::promptInt(const std::string& label, int defaultValue) {
    const std::string text = promptLine(label, std::to_string(defaultValue));
    try {
        std::size_t consumed = 0;
        const int value = std::stoi(text, &consumed);
        if (consumed != text.size()) {
            throw std::invalid_argument("Некорректное целое число: " + text);
        }
        return value;
    } catch (const std::exception&) {
        throw std::invalid_argument("Некорректное целое число: " + text);
    }
}

} // namespace generic::cli
