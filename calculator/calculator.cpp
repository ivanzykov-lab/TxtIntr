#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <sstream>
#include <iomanip>

using namespace std;

// Функция для вычисления среднего арифметического
double calculateMean(const vector<double>& numbers) {
    double sum = 0.0;
    for (double num : numbers) {
        sum += num;
    }
    return sum / numbers.size();
}

// Функция для вычисления медианы
double calculateMedian(vector<double> numbers) {
    sort(numbers.begin(), numbers.end());
    size_t size = numbers.size();
    
    if (size % 2 == 0) {
        // Четное количество элементов - среднее двух центральных
        return (numbers[size/2 - 1] + numbers[size/2]) / 2.0;
    } else {
        // Нечетное количество элементов - центральный элемент
        return numbers[size/2];
    }
}

// Функция для вывода справки
void printHelp() {
    cout << "Статистический калькулятор\n";
    cout << "Использование:\n";
    cout << "  calculator --operation <операция> [операнды...]\n";
    cout << "  calculator -o <операция> [операнды...]\n\n";
    cout << "Поддерживаемые операции:\n";
    cout << "  mean     - среднее арифметическое\n";
    cout << "  median   - медиана\n\n";
    cout << "Количество операндов: от 6 до 8\n";
    cout << "Примеры:\n";
    cout << "  calculator --operation mean 1 2 3 4 5 6\n";
    cout << "  calculator -o median 10 20 30 40 50 60 70\n";
}

// Функция для проверки корректности количества операндов
bool validateOperandCount(int count) {
    return count >= 6 && count <= 8;
}

// Функция для преобразования строки в число с проверкой
bool parseDouble(const string& str, double& result) {
    try {
        result = stod(str);
        return true;
    } catch (const exception& e) {
        return false;
    }
}

int main(int argc, char* argv[]) {
    // Если нет параметров - выводим справку
    if (argc == 1) {
        printHelp();
        return 0;
    }

    string operation;
    vector<double> operands;

    // Парсинг аргументов командной строки
    for (int i = 1; i < argc; i++) {
        string arg = argv[i];
        
        if (arg == "--operation" || arg == "-o") {
            // Следующий аргумент - операция
            if (i + 1 < argc) {
                operation = argv[++i];
            } else {
                cerr << "Ошибка: не указана операция после " << arg << endl;
                return 1;
            }
        } else {
            // Позиционный аргумент - операнд
            double operand;
            if (parseDouble(arg, operand)) {
                operands.push_back(operand);
            } else {
                cerr << "Ошибка: некорректный операнд: " << arg << endl;
                return 1;
            }
        }
    }

    // Проверка наличия операции
    if (operation.empty()) {
        cerr << "Ошибка: не указана операция. Используйте --operation или -o\n";
        printHelp();
        return 1;
    }

    // Проверка количества операндов
    if (!validateOperandCount(operands.size())) {
        cerr << "Ошибка: количество операндов должно быть от 6 до 8. Получено: " 
             << operands.size() << endl;
        return 1;
    }

    // Выполнение операции
    double result;
    if (operation == "mean") {
        result = calculateMean(operands);
        cout << "Среднее арифметическое: ";
    } else if (operation == "median") {
        result = calculateMedian(operands);
        cout << "Медиана: ";
    } else {
        cerr << "Ошибка: неизвестная операция: " << operation << endl;
        cerr << "Поддерживаемые операции: mean, median\n";
        return 1;
    }

    // Вывод результата с точностью до 2 знаков после запятой
    cout << fixed << setprecision(2) << result << endl;

    return 0;
}