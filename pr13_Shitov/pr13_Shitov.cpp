// pr13_Shitov.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//


#include <iostream>
#include <fstream>
#include <string>
#include <Windows.h>
#include <ctime>
#include <conio.h>

using namespace std;

struct ProcessInfo
{
    DWORD PID;
    HANDLE hProcess;
    DWORD priority;
    ULONGLONG startTime;
    ULONGLONG endTime;
    BOOL isFinished;
};

string GetPriority(DWORD priority)
{
    if (priority == IDLE_PRIORITY_CLASS) return "IDLE";
    if (priority == BELOW_NORMAL_PRIORITY_CLASS) return "BELOW";
    if (priority == NORMAL_PRIORITY_CLASS) return "NORMAL";
    if (priority == ABOVE_NORMAL_PRIORITY_CLASS) return "ABOVE";
    if (priority == HIGH_PRIORITY_CLASS) return "HIGH";
    return "NORMAL";
}

int main()
{
    setlocale(LC_ALL, "Russian");
    ProcessInfo processes[5];
    int n;
    do
    {
        system("cls");
        cout << "Введите сколько процессов запустить (2-5): "; cin >> n;
        if (n < 2 || n > 5) {
            cout << "Неверный ввод!!!";
            Sleep(1700);
        }
    } while (n < 2 || n > 5);

    int startDiap, endDiap;
    cout << "Введите начало и конец диапазона вычислений(через пробел): "; cin >> startDiap >> endDiap;

    int choice1;
    cout << "Выберите в каком режиме приоритетов запустить программу:" << endl <<
        "    1. У всех участников одинаковый класс приоритета (NORMAL)" << endl <<
        "    2. Задать приоритеты вручную для каждого участника" << endl <<
        ">>> ";
    do {
        cin >> choice1;
        if (choice1 < 1 || choice1 > 2) {
            cout << "Выберите доступный режим!!!" << endl << ">>> ";
            Sleep(1700);
        }
    } while (choice1 < 1 || choice1 > 2);

    if (choice1 == 1)
    {
        for (int i = 0; i < n; i++)
        {
            processes[i].priority = NORMAL_PRIORITY_CLASS;
        }
    }
    else if (choice1 == 2)
    {
        cout << "Выберите нужный приоритет:" << endl <<
            "    1. IDLE" << endl <<
            "    2. BELOW" << endl <<
            "    3. NORMAL" << endl <<
            "    4. ABOVE" << endl <<
            "    5. HIGH" << endl;
        for (int i = 0; i < n; i++)
        {
            int startPriority;
            cout << "Робот " << i + 1 << " приоритет - "; cin >> startPriority;
            if (startPriority == 1) processes[i].priority = IDLE_PRIORITY_CLASS;
            else if (startPriority == 2) processes[i].priority = BELOW_NORMAL_PRIORITY_CLASS;
            else if (startPriority == 3) processes[i].priority = NORMAL_PRIORITY_CLASS;
            else if (startPriority == 4) processes[i].priority = ABOVE_NORMAL_PRIORITY_CLASS;
            else if (startPriority == 5) processes[i].priority = HIGH_PRIORITY_CLASS;
            else processes[i].priority = NORMAL_PRIORITY_CLASS;
        }
    }

    cout << "\nЗапуск процессов...\n";
    for (int i = 0; i < n; i++)
    {
        string cmd = "pr13_Shitov_race.exe " + to_string(startDiap) + " " + to_string(endDiap);
        wstring wCmd(cmd.begin(), cmd.end());

        STARTUPINFO si; PROCESS_INFORMATION pi;
        ZeroMemory(&si, sizeof(si)); si.cb = sizeof(si); ZeroMemory(&pi, sizeof(pi));

        if (CreateProcess(NULL, &wCmd[0], NULL, NULL, FALSE, CREATE_NEW_CONSOLE, NULL, NULL, &si, &pi)) {
            processes[i].PID = pi.dwProcessId;
            processes[i].hProcess = pi.hProcess;
            processes[i].startTime = GetTickCount64();
            processes[i].isFinished = FALSE;
            SetPriorityClass(pi.hProcess, processes[i].priority);
            CloseHandle(pi.hThread);
            cout << "Процесс " << i + 1 << " запущен (PID: " << processes[i].PID << ")\n";
        }
        else {
            cout << "Ошибка создания процесса " << i + 1 << "! Код: " << GetLastError() << "\n";
            processes[i].hProcess = NULL;
            processes[i].isFinished = TRUE;
            return 1;
        }
    }

    cout << "\nВведите 'p' чтобы сменить приоритет процесса\n";
    cout << "Или введите 'r', чтобы вывести результаты.\n";

    int active = n;
    while (active > 0) {
        int id = 0, p = 0;

        active = 0;
        for (int i = 0; i < n; i++) {
            if (!processes[i].isFinished) {
                DWORD exitCode;
                GetExitCodeProcess(processes[i].hProcess, &exitCode);
                if (exitCode != STILL_ACTIVE) {
                    processes[i].isFinished = TRUE;
                    processes[i].endTime = GetTickCount64();
                    cout << "=== Процесс " << i + 1 << " ФИНИШИРОВАЛ! ===\n";
                }
                else {
                    active++;
                }
            }
        }

        if (active == 0) break;

        if (_kbhit())
        {
            char key = _getch();
            if (key == 'p') {
                int id, p;
                cout << "\nВведите [ID процесса (1-" << n << ")] и [Новый приоритет (1-IDLE, 2-BELOW, 3-NORMAL, 4-ABOVE, 5-HIGH)]: ";
                cin >> id >> p;
                if (id >= 1 && id <= n && p >= 1 && p <= 5) {
                    DWORD newP = NORMAL_PRIORITY_CLASS;
                    if (p == 1) newP = IDLE_PRIORITY_CLASS;
                    else if (p == 2) newP = BELOW_NORMAL_PRIORITY_CLASS;
                    else if (p == 3) newP = NORMAL_PRIORITY_CLASS;
                    else if (p == 4) newP = ABOVE_NORMAL_PRIORITY_CLASS;
                    else if (p == 5) newP = HIGH_PRIORITY_CLASS;

                    if (!processes[id - 1].isFinished) {
                        SetPriorityClass(processes[id - 1].hProcess, newP);
                        processes[id - 1].priority = newP;
                        cout << ">> процесс " << id << " теперь " << GetPriority(newP) << "\n";
                    }
                    else {
                        cout << "Этот процесс уже финишировал!\n";
                    }
                }
                else if (id == 0) {
                    break;
                }
            }
            else if (key == 'r') {
                cout << "\nожидание финиша...\n";
                break;
            }
        }
    }

    for (int i = 0; i < n; i++) {
        if (processes[i].hProcess != NULL && processes[i].hProcess != INVALID_HANDLE_VALUE) {
            WaitForSingleObject(processes[i].hProcess, INFINITE);
            if (!processes[i].isFinished) processes[i].endTime = GetTickCount64();
        }
    }

    cout << "\n===РЕЗУЛЬТАТЫ ГОНКИ===\n";
    cout << "№\tPID\tПриоритет\tВремя (мс)\n";

    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if ((processes[j].endTime - processes[j].startTime) > (processes[j + 1].endTime - processes[j + 1].startTime)) {
                ProcessInfo temp = processes[j];
                processes[j] = processes[j + 1];
                processes[j + 1] = temp;
            }
        }
    }

    for (int i = 0; i < n; i++) {
        int id;
        cout << (i + 1) << "\t" << processes[i].PID << "\t"
            << GetPriority(processes[i].priority) << "\t\t"
            << (processes[i].endTime - processes[i].startTime) << "\n";
    }

    for (int i = 0; i < n; i++)
    {
        if (processes[i].hProcess != NULL && processes[i].hProcess != INVALID_HANDLE_VALUE)
        {
            CloseHandle(processes[i].hProcess);
            processes[i].hProcess = NULL;
        }
    }
    _getch();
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
