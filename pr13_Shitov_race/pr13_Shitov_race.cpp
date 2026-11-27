// pr13_Shitov_race.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <iostream>
#include <cstdlib>
#include <cmath>
#include <Windows.h>
#include <conio.h>

using namespace std;

bool isPrime(int n) {
    if (n <= 1) return false;
    for (int i = 2; i <= sqrt(n); i++) {
        if (n % i == 0) return false;
    }
    return true;
}

int main(int argc, char* argv[]) {
    setlocale(LC_ALL, "Russian");

    if (argc < 3) {
        cout << "Ошибка, аргументы не переданы\n";
        return 1;
    }

    int startRange = atoi(argv[1]);
    int endRange = atoi(argv[2]);
    int primeCount = 0;

    Sleep(500);

    DWORD startTime = GetTickCount();

    for (int i = startRange; i <= endRange; i++) {
        if (isPrime(i)) {
            primeCount++;
        }
    }

    DWORD endTime = GetTickCount();

    cout << "--- Вычислитель завершил работу ---\n";
    cout << "Диапазон: [" << startRange << " ... " << endRange << "]\n";
    cout << "Найдено простых чисел: " << primeCount << "\n";
    cout << "Время работы: " << (endTime - startTime) << " мс\n";

    cout << endl << endl;

    return 0;
}

// Запуск программы: CTRL+F5 или меню "Отладка" > "Запуск без отладки"
// Отладка программы: F5 или меню "Отладка" > "Запустить отладку"

// Советы по началу работы 
//   1. В окне обозревателя решений можно добавлять файлы и управлять ими.
//   2. В окне Team Explorer можно подключиться к системе управления версиями.
//   3. В окне "Выходные данные" можно просматривать выходные данные сборки и другие сообщения.
//   4. В окне "Список ошибок" можно просматривать ошибки.
//   5. Последовательно выберите пункты меню "Проект" > "Добавить новый элемент", чтобы создать файлы кода, или "Проект" > "Добавить существующий элемент", чтобы добавить в проект существующие файлы кода.
//   6. Чтобы снова открыть этот проект позже, выберите пункты меню "Файл" > "Открыть" > "Проект" и выберите SLN-файл.
