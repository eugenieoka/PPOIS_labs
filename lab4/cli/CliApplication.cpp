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

template <typename Iterator>
void printVertexRange(std::ostream& output, Iterator first, Iterator last) {
    if (first == last) {
        output << "нет\n";
        return;
    }
    bool firstItem = true;
    for (; first != last; ++first) {
        if (!firstItem) {
            output << ", ";
        }
        output << *first;
        firstItem = false;
    }
    output << '\n';
}

template <typename Iterator>
void printEdgeRange(std::ostream& output, Iterator first, Iterator last) {
    if (first == last) {
        output << "нет\n";
        return;
    }
    bool firstItem = true;
    for (; first != last; ++first) {
        const auto edge = *first;
        if (!firstItem) {
            output << ", ";
        }
        output << "(" << edge.first << ", " << edge.second << ")";
        firstItem = false;
    }
    output << '\n';
}

std::string requireNonEmpty(const std::string& value, const std::string& message) {
    if (value.empty()) {
        throw std::invalid_argument(message);
    }
    return value;
}

const char* yesNo(bool value) {
    return value ? "да" : "нет";
}

void printVertexInfo(std::ostream& output, const Graph<std::string>& graph,
                     const std::string& vertex) {
    const bool present = graph.hasVertex(vertex);
    output << "Вершина " << vertex << ": " << yesNo(present);
    if (present) {
        output << ", степень " << graph.vertexDegree(vertex);
    }
    output << '\n';
}

void printEdgeInfo(std::ostream& output, const Graph<std::string>& graph,
                   const std::string& edgeText) {
    std::istringstream parser(edgeText);
    std::string first;
    std::string second;
    std::string extra;
    if (!(parser >> first >> second) || (parser >> extra)) {
        throw std::invalid_argument("Укажите ровно две вершины");
    }
    const bool present = graph.hasEdge(first, second);
    output << "Ребро (" << first << ", " << second << "): " << yesNo(present);
    if (present) {
        output << ", степень " << graph.edgeDegree(first, second);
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
            switch (choice) {
                case 1:
                    runSortingMenu();
                    break;
                case 2:
                    runGraphMenu();
                    break;
                case 0:
                    output_ << "До свидания!\n";
                    return 0;
                default:
                    output_ << "Неизвестный пункт меню.\n";
                    break;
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
            << "  2. Граф\n"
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

void CliApplication::runGraphMenu() {
    while (!inputClosed_) {
        output_ << "\n--- Граф (неориентированный, матрица смежности) ---\n"
                << "  1. Добавить вершину\n"
                << "  2. Добавить ребро\n"
                << "  3. Удалить вершину по значению\n"
                << "  4. Удалить ребро по значению\n"
                << "  5. Удалить вершину по итератору\n"
                << "  6. Удалить ребро по итератору\n"
                << "  7. Показать вершины\n"
                << "  8. Показать рёбра\n"
                << "  9. Инцидентные рёбра и смежные вершины\n"
                << " 10. Наличие, степени и текстовое представление\n"
                << " 11. Очистить граф\n"
                << " 12. Демонстрация копирования и сравнений\n"
                << " 13. Загрузить демо-граф\n"
                << "  0. Назад\n";
        try {
            const int choice = promptInt("Выбор", 0);
            switch (choice) {
                case 1:
                    addGraphVertex();
                    break;
                case 2:
                    addGraphEdge();
                    break;
                case 3:
                    removeGraphVertex();
                    break;
                case 4:
                    removeGraphEdge();
                    break;
                case 5:
                    removeGraphVertexByIterator();
                    break;
                case 6:
                    removeGraphEdgeByIterator();
                    break;
                case 7:
                    showGraphVertices();
                    break;
                case 8:
                    showGraphEdges();
                    break;
                case 9:
                    showIncidentAndAdjacent();
                    break;
                case 10:
                    showGraphDetails();
                    break;
                case 11:
                    clearGraph();
                    break;
                case 12:
                    runGraphCopyDemo();
                    break;
                case 13:
                    loadDemoGraph();
                    break;
                case 0:
                    return;
                default:
                    output_ << "Неизвестный пункт меню.\n";
                    break;
            }
        } catch (const std::exception& error) {
            output_ << "Ошибка: " << error.what() << '\n';
        }
    }
}

void CliApplication::addGraphVertex() {
    const std::string vertex = promptLine("Имя вершины", "");
    graph_.addVertex(requireNonEmpty(vertex, "Имя вершины не должно быть пустым"));
    output_ << "Вершина добавлена.\n";
}

void CliApplication::addGraphEdge() {
    const std::string from = promptLine("Первая вершина", "");
    const std::string to = promptLine("Вторая вершина", "");
    graph_.addEdge(requireNonEmpty(from, "Имя первой вершины не должно быть пустым"),
                   requireNonEmpty(to, "Имя второй вершины не должно быть пустым"));
    output_ << "Ребро добавлено.\n";
}

void CliApplication::removeGraphVertex() {
    const std::string vertex = promptLine("Имя вершины", "");
    graph_.removeVertex(requireNonEmpty(vertex, "Имя вершины не должно быть пустым"));
    output_ << "Вершина удалена.\n";
}

void CliApplication::removeGraphEdge() {
    const std::string from = promptLine("Первая вершина", "");
    const std::string to = promptLine("Вторая вершина", "");
    graph_.removeEdge(
        requireNonEmpty(from, "Имя первой вершины не должно быть пустым"),
        requireNonEmpty(to, "Имя второй вершины не должно быть пустым"));
    output_ << "Ребро удалено.\n";
}

void CliApplication::removeGraphVertexByIterator() {
    const std::string vertex = promptLine("Имя вершины", "");
    graph_.removeVertex(graph_.findVertex(
        requireNonEmpty(vertex, "Имя вершины не должно быть пустым")));
    output_ << "Вершина удалена по итератору.\n";
}

void CliApplication::removeGraphEdgeByIterator() {
    const std::string from = promptLine("Первая вершина", "");
    const std::string to = promptLine("Вторая вершина", "");
    const auto edge = graph_.findEdge(
        requireNonEmpty(from, "Имя первой вершины не должно быть пустым"),
        requireNonEmpty(to, "Имя второй вершины не должно быть пустым"));
    graph_.removeEdge(edge);
    output_ << "Ребро удалено по итератору.\n";
}

void CliApplication::showGraphVertices() const {
    output_ << "Вершины в прямом порядке: ";
    printVertexRange(output_, graph_.verticesBegin(), graph_.verticesEnd());
    output_ << "Вершины в обратном порядке: ";
    printVertexRange(output_, graph_.verticesRBegin(), graph_.verticesREnd());
}

void CliApplication::showGraphEdges() const {
    output_ << "Рёбра в прямом порядке: ";
    printEdgeRange(output_, graph_.edgesBegin(), graph_.edgesEnd());
    output_ << "Рёбра в обратном порядке: ";
    printEdgeRange(output_, graph_.edgesRBegin(), graph_.edgesREnd());
}

void CliApplication::showIncidentAndAdjacent() {
    const std::string vertex = promptLine("Имя вершины", "");
    const std::string name = requireNonEmpty(vertex, "Имя вершины не должно быть пустым");
    output_ << "Инцидентные рёбра в прямом порядке: ";
    printEdgeRange(output_, graph_.incidentEdgesBegin(name), graph_.incidentEdgesEnd(name));
    output_ << "Инцидентные рёбра в обратном порядке: ";
    printEdgeRange(output_, graph_.incidentEdgesRBegin(name), graph_.incidentEdgesREnd(name));
    output_ << "Смежные вершины в прямом порядке: ";
    printVertexRange(output_, graph_.adjacentVerticesBegin(name), graph_.adjacentVerticesEnd(name));
    output_ << "Смежные вершины в обратном порядке: ";
    printVertexRange(output_, graph_.adjacentVerticesRBegin(name),
                     graph_.adjacentVerticesREnd(name));
}

void CliApplication::showGraphDetails() {
    output_ << "Текстовое представление: " << graph_.toString() << '\n';
    const std::string vertex =
        promptLine("Вершина для проверки (пусто - пропустить)", "");
    if (!vertex.empty()) {
        printVertexInfo(output_, graph_, vertex);
    }
    const std::string edgeText =
        promptLine("Ребро: две вершины через пробел (пусто - пропустить)", "");
    if (!edgeText.empty()) {
        printEdgeInfo(output_, graph_, edgeText);
    }
}

void CliApplication::clearGraph() {
    graph_.clear();
    output_ << "Граф очищен.\n";
}

void CliApplication::runGraphCopyDemo() {
    Graph<std::string> copy(graph_);
    std::string marker = "__copy__";
    while (copy.hasVertex(marker)) {
        marker += "_";
    }
    copy.addVertex(marker);
    Graph<std::string> assigned;
    assigned = graph_;
    const Graph<std::string> empty;

    output_ << "graph == assigned после присваивания: " << yesNo(graph_ == assigned) << '\n'
            << "graph == copy после добавления вершины в copy: " << yesNo(graph_ == copy) << '\n'
            << "graph != copy: " << yesNo(graph_ != copy) << '\n'
            << "Вершина " << marker << " есть в copy: " << yesNo(copy.hasVertex(marker)) << '\n'
            << "Вершина " << marker << " есть в graph: " << yesNo(graph_.hasVertex(marker))
            << '\n'
            << "empty < graph: " << yesNo(empty < graph_) << '\n'
            << "graph >= empty: " << yesNo(graph_ >= empty) << '\n';
}

void CliApplication::loadDemoGraph() {
    Graph<std::string> demo;
    demo.addVertex("A");
    demo.addVertex("B");
    demo.addVertex("C");
    demo.addVertex("D");
    demo.addEdge("A", "B");
    demo.addEdge("B", "C");
    demo.addEdge("C", "D");
    demo.addEdge("D", "A");
    graph_ = std::move(demo);
    output_ << "Демо-граф загружен: " << graph_.toString() << '\n';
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
