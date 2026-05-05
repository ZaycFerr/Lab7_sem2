// variant4_thread.cpp
#include <iostream>
#include <vector>
#include <random>
#include <chrono>
#include <thread>
#include <mutex>
#include <atomic>
#include <iomanip>

using namespace std;
using namespace chrono;

// Мьютекс для синхронизации вывода (опционально, чтобы избежать перемешивания)
mutex coutMutex;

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
        // Используем мьютекс для упорядоченного вывода (можно закомментировать для эксперимента)
        lock_guard<mutex> lock(coutMutex);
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

// Функция для вывода массива
void printArray(const vector<double>& arr, const string& title) {
    cout << title;
    for (size_t i = 0; i < arr.size(); ++i) {
        cout << fixed << setprecision(3) << arr[i];
        if (i < arr.size() - 1) cout << ", ";
    }
    cout << endl;
}

// Функция для проверки отсортированности массива
bool isSorted(const vector<double>& arr, int start, int end) {
    for (int i = start; i < end - 1; ++i) {
        if (arr[i] > arr[i + 1]) return false;
    }
    return true;
}

int main() {
    const int ARRAY_SIZE = 12;  // Четное число для удобного разделения
    const int HALF = ARRAY_SIZE / 2;

    cout << "========== Вариант 4 (thread) ==========" << endl;

    // ========== Эксперимент 1: Без задержки ==========
    cout << "\n--- Эксперимент 1: Без задержки (delayMs = 0) ---" << endl;

    vector<double> arr1 = generateRandomArray(ARRAY_SIZE, 0.0, 100.0);
    printArray(arr1, "Исходный массив: ");
    cout << endl;

    cout << "Результат работы потоков:" << endl;
    cout << "------------------------" << endl;

    auto startTime = steady_clock::now();

    // Создание и запуск потоков
    thread thread1(sortAndPrint, ref(arr1), 0, HALF, "thread1", 0);
    thread thread2(sortAndPrint, ref(arr1), HALF, ARRAY_SIZE, "thread2", 0);

    // Ожидание завершения первых двух потоков
    thread1.join();
    thread2.join();

    // Третий поток для полной сортировки
    thread thread3(sortAndPrint, ref(arr1), 0, ARRAY_SIZE, "thread3", 0);
    thread3.join();

    auto endTime = steady_clock::now();
    auto duration = duration_cast<milliseconds>(endTime - startTime);

    cout << "------------------------" << endl;
    cout << "Главный поток: Все дочерние потоки завершили работу" << endl;
    cout << "Время выполнения: " << duration.count() << " мс" << endl;

    // Проверка сортировки
    cout << "Массив отсортирован: " << (isSorted(arr1, 0, ARRAY_SIZE) ? "Да" : "Нет") << endl;

    // ========== Эксперимент 2: С задержкой 10 мс ==========
    cout << "\n\n--- Эксперимент 2: С задержкой 10 мс ---" << endl;

    vector<double> arr2 = generateRandomArray(ARRAY_SIZE, 0.0, 100.0);
    printArray(arr2, "Исходный массив: ");
    cout << endl;

    cout << "Результат работы потоков (с задержкой):" << endl;
    cout << "------------------------" << endl;

    startTime = steady_clock::now();

    thread thread1d(sortAndPrint, ref(arr2), 0, HALF, "thread1", 10);
    thread thread2d(sortAndPrint, ref(arr2), HALF, ARRAY_SIZE, "thread2", 10);

    thread1d.join();
    thread2d.join();

    thread thread3d(sortAndPrint, ref(arr2), 0, ARRAY_SIZE, "thread3", 10);
    thread3d.join();

    endTime = steady_clock::now();
    duration = duration_cast<milliseconds>(endTime - startTime);

    cout << "------------------------" << endl;
    cout << "Главный поток: Все дочерние потоки завершили работу" << endl;
    cout << "Время выполнения: " << duration.count() << " мс" << endl;

    cout << "Массив отсортирован: " << (isSorted(arr2, 0, ARRAY_SIZE) ? "Да" : "Нет") << endl;

    // ========== Многократный запуск для анализа ==========
    cout << "\n\n--- Анализ: 5 запусков с одинаковыми данными ---" << endl;

    // Фиксируем seed для воспроизводимости
    const unsigned int FIXED_SEED = 12345;

    for (int run = 1; run <= 5; ++run) {
        cout << "\nЗапуск " << run << ":" << endl;

        // Генерация массива с фиксированным seed
        mt19937 gen(FIXED_SEED);
        uniform_real_distribution<double> dis(0.0, 100.0);

        vector<double> testArr(ARRAY_SIZE);
        for (int i = 0; i < ARRAY_SIZE; ++i) {
            testArr[i] = dis(gen);
        }

        cout << "Исходный: ";
        for (int i = 0; i < ARRAY_SIZE; ++i) {
            cout << fixed << setprecision(2) << testArr[i];
            if (i < ARRAY_SIZE - 1) cout << ", ";
        }
        cout << endl;

        // Запуск потоков без мьютекса для наблюдения перемешивания вывода
        cout << "Потоковый вывод (может перемешиваться):" << endl;

        auto t1 = thread([&testArr, HALF, ARRAY_SIZE]() {
            bubbleSort(testArr, 0, HALF);
            for (int i = 0; i < HALF; ++i) {
                cout << "thread1: " << fixed << setprecision(2) << testArr[i] << endl;
            }
        });

        auto t2 = thread([&testArr, HALF, ARRAY_SIZE]() {
            bubbleSort(testArr, HALF, ARRAY_SIZE);
            for (int i = HALF; i < ARRAY_SIZE; ++i) {
                cout << "thread2: " << fixed << setprecision(2) << testArr[i] << endl;
            }
        });

        t1.join();
        t2.join();

        bubbleSort(testArr, 0, ARRAY_SIZE);
        for (int i = 0; i < ARRAY_SIZE; ++i) {
            cout << "thread3: " << fixed << setprecision(2) << testArr[i] << endl;
        }

        cout << "--- Запуск " << run << " завершен ---" << endl;
    }

    return 0;
}