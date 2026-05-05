// variant4_async.cpp
#include <iostream>
#include <vector>
#include <random>
#include <chrono>
#include <thread>
#include <future>
#include <algorithm>
#include <iomanip>

using namespace std;
using namespace chrono;

// Функция пузырьковой сортировки
void bubbleSort(vector<double>& arr, int start, int end) {
    for (int i = start; i < end - 1; ++i) {
        for (int j = start; j < end - 1 - (i - start); ++j) {
            if (arr[j] > arr[j + 1]) {
                swap(arr[j], arr[j + 1]);
            }
        }
    }
}

// Общая потоковая функция для сортировки и печати
void sortAndPrint(vector<double>& arr, int start, int end, const string& threadName, int delayMs = 0) {
    // Сортировка указанной части массива
    bubbleSort(arr, start, end);

    // Печать элементов с именем потока
    for (int i = start; i < end; ++i) {
        cout << threadName << ": " << fixed << setprecision(3) << arr[i] << endl;
        if (delayMs > 0) {
            this_thread::sleep_for(milliseconds(delayMs));
        }
    }
}

// Функция для заполнения массива случайными числами
vector<double> generateRandomArray(int size, double minVal = 0.0, double maxVal = 100.0) {
    random_device rd;
    mt19937 gen(rd());
    uniform_real_distribution<double> dis(minVal, maxVal);

    vector<double> arr(size);
    for (int i = 0; i < size; ++i) {
        arr[i] = dis(gen);
    }
    return arr;
}

int main() {
    const int ARRAY_SIZE = 12;  // Четное число для удобного разделения
    const int HALF = ARRAY_SIZE / 2;

    cout << "========== Вариант 4 (async/future) ==========" << endl;
    cout << "Исходный массив:" << endl;

    // Заполнение массива
    vector<double> arr = generateRandomArray(ARRAY_SIZE, 0.0, 100.0);

    // Вывод исходного массива
    for (int i = 0; i < ARRAY_SIZE; ++i) {
        cout << fixed << setprecision(3) << arr[i];
        if (i < ARRAY_SIZE - 1) cout << ", ";
    }
    cout << endl << endl;

    cout << "Запуск потоков (без задержки):" << endl;
    cout << "----------------------------------------" << endl;

    auto startTime = steady_clock::now();

    // Запуск трех потоков через async
    // Поток 1: сортировка первой половины
    auto future1 = async(launch::async, sortAndPrint, ref(arr), 0, HALF, "thread1", 0);

    // Поток 2: сортировка второй половины
    auto future2 = async(launch::async, sortAndPrint, ref(arr), HALF, ARRAY_SIZE, "thread2", 0);

    // Ожидание завершения первых двух потоков
    future1.get();
    future2.get();

    // Поток 3: полная сортировка (массив уже частично отсортирован)
    auto future3 = async(launch::async, sortAndPrint, ref(arr), 0, ARRAY_SIZE, "thread3", 0);
    future3.get();

    auto endTime = steady_clock::now();
    auto duration = duration_cast<milliseconds>(endTime - startTime);

    cout << "----------------------------------------" << endl;
    cout << "Главный поток: Все дочерние потоки завершили работу" << endl;
    cout << "Время выполнения: " << duration.count() << " мс" << endl;

    // Вторая часть эксперимента с задержкой
    cout << "\n\n========== Тест с задержкой 10 мс ==========" << endl;

    arr = generateRandomArray(ARRAY_SIZE, 0.0, 100.0);

    cout << "Исходный массив:" << endl;
    for (int i = 0; i < ARRAY_SIZE; ++i) {
        cout << fixed << setprecision(3) << arr[i];
        if (i < ARRAY_SIZE - 1) cout << ", ";
    }
    cout << endl << endl;

    cout << "Запуск потоков (с задержкой 10 мс):" << endl;
    cout << "----------------------------------------" << endl;

    startTime = steady_clock::now();

    auto future1d = async(launch::async, sortAndPrint, ref(arr), 0, HALF, "thread1", 10);
    auto future2d = async(launch::async, sortAndPrint, ref(arr), HALF, ARRAY_SIZE, "thread2", 10);

    future1d.get();
    future2d.get();

    auto future3d = async(launch::async, sortAndPrint, ref(arr), 0, ARRAY_SIZE, "thread3", 10);
    future3d.get();

    endTime = steady_clock::now();
    duration = duration_cast<milliseconds>(endTime - startTime);

    cout << "----------------------------------------" << endl;
    cout << "Главный поток: Все дочерние потоки завершили работу" << endl;
    cout << "Время выполнения: " << duration.count() << " мс" << endl;

    return 0;
}