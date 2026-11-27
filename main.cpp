#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <functional>
#include <iomanip>
#include <iostream>
#include <limits>
#include <random>
#include <string>
#include <utility>
#include <vector>
using namespace std;

// ---------- Константы ----------
constexpr int N = 100;           // размер массива
constexpr int MIN_VAL = -99;     // диапазон случайных значений
constexpr int MAX_VAL = 99;
constexpr int STEP = 3;          // индивидуальное задание: каждый третий
constexpr int MULT_MIN = -2;     // диапазон множителя
constexpr int MULT_MAX = 5;
constexpr int RANGE_LO = -50;    // интервал для подсчёта
constexpr int RANGE_HI = 50;
constexpr int SORT_REPS = 1000;      // прогонов для сортировок
constexpr int FAST_REPS = 100000;    // прогонов для коротких операций
constexpr int QUERY_COUNT = 1000;    // чисел в наборе для поиска
constexpr int SEARCH_ROUNDS = 100;   // прогонов набора для поиска

using Array = array<int, N>;
using SortFn = function<void(Array&)>;

// ---------- Ввод ----------
int readInt(const string& prompt) {
    int x;
    cout << prompt;
    while (!(cin >> x)) {
        if (cin.eof()) exit(0);                               // конец ввода: выходим
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input, try again: ";
    }
    return x;
}

int readIndex(const string& prompt) {
    int i = readInt(prompt);
    while (i < 0 || i >= N)
        i = readInt("Index must be in [0, " + to_string(N - 1) + "], try again: ");
    return i;
}

// ---------- Массив ----------
int randomInRange(int lo, int hi) {
    static mt19937 gen(random_device{}());
    return uniform_int_distribution<>(lo, hi)(gen);
}

void randomFillArray(Array& arr) {
    for (int& x : arr) x = randomInRange(MIN_VAL, MAX_VAL);
}

void readArray(Array& arr) {
    cout << "Enter " << N << " integers:\n";
    for (int i = 0; i < N; ++i)
        arr[i] = readInt("arr[" + to_string(i) + "] = ");
}

void printArray(const Array& arr) {
    for (int x : arr) cout << x << ' ';
    cout << '\n';
}

void swapElements(Array& arr, int i, int j) {
    int tmp = arr[i];
    arr[i] = arr[j];
    arr[j] = tmp;
}

// ---------- Сортировки ----------
void bubbleSort(Array& arr) {
    for (int i = 0; i < N - 1; ++i) {
        bool swapped = false;
        for (int j = 0; j < N - i - 1; ++j)
            if (arr[j] > arr[j + 1]) { swapElements(arr, j, j + 1); swapped = true; }
        if (!swapped) break;
    }
}

void insertionSort(Array& arr) {
    for (int i = 1; i < N; ++i)
        for (int j = i; j > 0 && arr[j] < arr[j - 1]; --j)
            swapElements(arr, j, j - 1);
}

void selectionSort(Array& arr) {
    for (int i = 0; i < N - 1; ++i) {
        int minInd = i;
        for (int j = i + 1; j < N; ++j)
            if (arr[j] < arr[minInd]) minInd = j;
        swapElements(arr, i, minInd);
    }
}

void gnomeSort(Array& arr) {
    int i = 0;
    while (i < N) {
        if (i == 0 || arr[i] >= arr[i - 1]) ++i;
        else { swapElements(arr, i, i - 1); --i; }
    }
}

void quickSort(Array& arr, int low, int high) {
    if (low >= high) return;
    int pivot = arr[high];
    int i = low;
    for (int j = low; j < high; ++j)
        if (arr[j] < pivot) swapElements(arr, i++, j);
    swapElements(arr, i, high);
    quickSort(arr, low, i - 1);
    quickSort(arr, i + 1, high);
}

Array sortedCopy(const Array& arr) {
    Array s = arr;
    quickSort(s, 0, N - 1);
    return s;
}

// ---------- Min / Max ----------
pair<int, int> findMinMax(const Array& arr) {
    int mn = arr[0], mx = arr[0];
    for (int x : arr) {
        if (x < mn) mn = x;
        if (x > mx) mx = x;
    }
    return {mn, mx};
}

int averageMinMax(int mn, int mx) {
    return static_cast<int>(lround((mn + mx) / 2.0));
}

// ---------- Границы и поиск совпадений ----------
int lowerBound(const Array& arr, int value) {   // первая позиция, где arr[pos] >= value
    int lo = 0, hi = N;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (arr[mid] < value) lo = mid + 1;
        else hi = mid;
    }
    return lo;
}

int upperBound(const Array& arr, int value) {   // первая позиция, где arr[pos] > value
    int lo = 0, hi = N;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (arr[mid] <= value) lo = mid + 1;
        else hi = mid;
    }
    return lo;
}

vector<int> findAllIndices(const Array& arr, int value) {
    vector<int> result;
    for (int i = 0; i < N; ++i)
        if (arr[i] == value) result.push_back(i);
    return result;
}

vector<int> findAllIndicesSorted(const Array& arr, int value) {
    vector<int> result;
    for (int i = lowerBound(arr, value), end = upperBound(arr, value); i < end; ++i)
        result.push_back(i);
    return result;
}

void printIndices(const string& title, const vector<int>& idx) {
    cout << title << ": count = " << idx.size();
    if (!idx.empty()) {
        cout << ", indices:";
        for (int i : idx) cout << ' ' << i;
    }
    cout << '\n';
}

// ---------- Подсчёт меньше a / больше b ----------
int countLessBinary(const Array& arr, int a)    { return lowerBound(arr, a); }
int countGreaterBinary(const Array& arr, int b) { return N - upperBound(arr, b); }

int countLessLinear(const Array& arr, int a) {
    int cnt = 0;
    for (int x : arr) if (x < a) ++cnt;
    return cnt;
}

int countGreaterLinear(const Array& arr, int b) {
    int cnt = 0;
    for (int x : arr) if (x > b) ++cnt;
    return cnt;
}

// ---------- Поиск числа ----------
int binarySearch(const Array& arr, int value) {
    int lo = 0, hi = N - 1;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        if (arr[mid] == value) return mid;
        if (arr[mid] < value) lo = mid + 1;
        else hi = mid - 1;
    }
    return -1;
}

int linearSearch(const Array& arr, int value) {
    for (int i = 0; i < N; ++i)
        if (arr[i] == value) return i;
    return -1;
}

// ---------- Индивидуальное задание №3 ----------
void multiplyEveryThird(Array& arr) {
    for (int i = STEP - 1; i < N; i += STEP)
        arr[i] *= randomInRange(MULT_MIN, MULT_MAX);
}

int countInRange(const Array& arr, int lo, int hi) {
    int cnt = 0;
    for (int x : arr)
        if (x >= lo && x <= hi) ++cnt;
    return cnt;
}

// ---------- Замеры ----------
template <typename F>
double timeUs(F&& f) {
    auto t1 = chrono::steady_clock::now();
    f();
    auto t2 = chrono::steady_clock::now();
    return chrono::duration<double, micro>(t2 - t1).count();
}

double benchSort(const SortFn& sort, const Array& original, Array& result) {
    double total = 0;
    for (int r = 0; r < SORT_REPS; ++r) {
        result = original;                       // копия не входит в замер
        total += timeUs([&] { sort(result); });
    }
    return total / SORT_REPS;
}

template <typename F>
double avgTimeUs(F&& f, int reps = FAST_REPS) {
    volatile int sink = 0;
    return timeUs([&] { for (int i = 0; i < reps; ++i) sink = f(); }) / reps;
}

vector<int> makeQueries(int count) {
    vector<int> q(count);
    for (int& x : q) x = randomInRange(MIN_VAL, MAX_VAL);
    return q;
}

double avgSearchTimeUs(int (*search)(const Array&, int), const Array& arr,
                       const vector<int>& queries) {
    volatile int sink = 0;
    double total = timeUs([&] {
        for (int r = 0; r < SEARCH_ROUNDS; ++r)
            for (int q : queries) sink = search(arr, q);
    });
    return total / (SEARCH_ROUNDS * queries.size());
}

double avgSwapTimeUs(Array arr, int i, int j) {   // arr по значению: работаем с копией
    volatile int vi = i, vj = j;
    double total = timeUs([&] {
        for (int r = 0; r < FAST_REPS; ++r) swapElements(arr, vi, vj);
    });
    return total / FAST_REPS;
}

void printRow(const string& name, double us) {
    cout << left << setw(24) << name << right << setw(12) << us << " us\n";
}

// ---------- Пункты меню ----------
void runSorts(const Array& original) {
    const vector<pair<string, SortFn>> sorts = {
        {"Bubble sort",    bubbleSort},
        {"Insertion sort", insertionSort},
        {"Selection sort", selectionSort},
        {"Gnome sort",     gnomeSort},
        {"Quick sort",     [](Array& a) { quickSort(a, 0, N - 1); }},
    };
    cout << "\n=== Sorting (avg of " << SORT_REPS << " runs) ===\n";
    Array sorted;
    for (const auto& [name, fn] : sorts) {
        double us = benchSort(fn, original, sorted);
        printRow(name + (is_sorted(sorted.begin(), sorted.end()) ? "" : " (ERROR!)"), us);
    }
    cout << "Sorted array:\n";
    printArray(sorted);
}

void runMinMax(const Array& original) {
    const Array sorted = sortedCopy(original);
    const auto [mn, mx] = findMinMax(original);
    cout << "\n=== Min / Max (min = " << mn << ", max = " << mx << ") ===\n";
    printRow("Unsorted (one pass)", avgTimeUs([&] { auto [a, b] = findMinMax(original); return a + b; }));
    printRow("Sorted (first/last)", avgTimeUs([&] { return sorted.front() + sorted.back(); }));
}

void runAverage(const Array& original) {
    const Array sorted = sortedCopy(original);
    const auto [mn, mx] = findMinMax(original);
    const int target = averageMinMax(mn, mx);
    cout << "\n=== Average of min and max = " << target << " ===\n";
    printIndices("Unsorted", findAllIndices(original, target));
    printIndices("Sorted  ", findAllIndicesSorted(sorted, target));
    printRow("Unsorted (linear)", avgTimeUs([&] { return static_cast<int>(findAllIndices(original, target).size()); }));
    printRow("Sorted (binary)",   avgTimeUs([&] { return static_cast<int>(findAllIndicesSorted(sorted, target).size()); }));
}

void runCount(const Array& original) {
    const Array sorted = sortedCopy(original);
    cout << "\n=== Count of elements < a and > b (sorted array) ===\n";
    const int a = readInt("Enter a: ");
    const int b = readInt("Enter b: ");
    cout << "Less than " << a << ":    binary = " << countLessBinary(sorted, a)
         << ", linear = " << countLessLinear(sorted, a) << '\n';
    cout << "Greater than " << b << ": binary = " << countGreaterBinary(sorted, b)
         << ", linear = " << countGreaterLinear(sorted, b) << '\n';
    printRow("Less (binary)",    avgTimeUs([&] { return countLessBinary(sorted, a); }));
    printRow("Less (linear)",    avgTimeUs([&] { return countLessLinear(sorted, a); }));
    printRow("Greater (binary)", avgTimeUs([&] { return countGreaterBinary(sorted, b); }));
    printRow("Greater (linear)", avgTimeUs([&] { return countGreaterLinear(sorted, b); }));
}

void runSearch(const Array& original) {
    const Array sorted = sortedCopy(original);
    cout << "\n=== Search for a number (sorted array) ===\n";
    const int x = readInt("Enter number to find: ");
    const int posBin = binarySearch(sorted, x);
    const int posLin = linearSearch(sorted, x);
    cout << "Binary: " << (posBin != -1 ? "found at index " + to_string(posBin) : "not found") << '\n';
    cout << "Linear: " << (posLin != -1 ? "found at index " + to_string(posLin) : "not found") << '\n';

    const vector<int> queries = makeQueries(QUERY_COUNT);
    printRow("Binary search", avgSearchTimeUs(binarySearch, sorted, queries));
    printRow("Linear search", avgSearchTimeUs(linearSearch, sorted, queries));
}

void runSwap(const Array& original) {
    cout << "\n=== Swap two elements ===\n";
    const int i1 = readIndex("Enter first index: ");
    const int i2 = readIndex("Enter second index: ");
    Array swapped = original;
    cout << "Before: arr[" << i1 << "] = " << swapped[i1]
         << ", arr[" << i2 << "] = " << swapped[i2] << '\n';
    swapElements(swapped, i1, i2);
    cout << "After:  arr[" << i1 << "] = " << swapped[i1]
         << ", arr[" << i2 << "] = " << swapped[i2] << '\n';
    const double us = avgSwapTimeUs(original, i1, i2);
    printRow("Swap (avg)", us);
    cout << "= " << us * 1000 << " ns\n";
}

void runIndividual(const Array& original) {
    cout << "\n=== Individual task 3 ===\n";
    Array modified = original;
    multiplyEveryThird(modified);
    cout << "Before:\n";
    printArray(original);
    cout << "After:\n";
    printArray(modified);
    cout << "Elements in [" << RANGE_LO << ", " << RANGE_HI << "]: "
         << countInRange(modified, RANGE_LO, RANGE_HI)
         << " (before multiplication: " << countInRange(original, RANGE_LO, RANGE_HI) << ")\n";
}

// ---------- Меню ----------
void printMenu() {
    cout << "\n========== MENU ==========\n"
            " 1. New random array\n"
            " 2. Enter array manually\n"
            " 3. Show array\n"
            " 4. Sorting and timing\n"
            " 5. Min / Max\n"
            " 6. Average of min/max and matches\n"
            " 7. Count < a and > b\n"
            " 8. Binary vs linear search\n"
            " 9. Swap two elements\n"
            "10. Individual task 3\n"
            " 0. Exit\n";
}

int main() {
    cout << fixed << setprecision(3);

    Array original;
    randomFillArray(original);

    while (true) {
        printMenu();
        switch (readInt("Choice: ")) {
            case 1:  randomFillArray(original); printArray(original); break;
            case 2:  readArray(original);                              break;
            case 3:  printArray(original);                             break;
            case 4:  runSorts(original);                               break;
            case 5:  runMinMax(original);                              break;
            case 6:  runAverage(original);                             break;
            case 7:  runCount(original);                               break;
            case 8:  runSearch(original);                              break;
            case 9:  runSwap(original);                                break;
            case 10: runIndividual(original);                          break;
            case 0:  return 0;
            default: cout << "Unknown option\n";
        }
    }
}