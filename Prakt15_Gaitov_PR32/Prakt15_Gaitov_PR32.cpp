#include <iostream>
#include <Windows.h>
#include <fstream>
#include <string>

using namespace std;

struct BankAccount {
    int accountNumber;
    int balance;
};

BankAccount bankPays;

string _file = "Bank.bin";
string _file_log = "log.log";


void CreatFile() {
    ofstream file(_file, ios::binary);
    if (file.is_open()) {
        BankAccount x1 = { 10001, 10000 };

        file.write((char*)&x1, sizeof(x1));

        file.close();
    }
    else cout << "Ошибка при создании файла" << endl;
}

void Log(int pId, int bal_first, string& type, int summ, int bal_second, string& status) {
    ofstream log(_file_log, ios::app);
    if (log.is_open()) {
        log << pId << " | " << bal_first << " | " << type << " | " << summ << " | " << bal_second << " | " << status << endl;
        log.close();
    }
}

void Bal(HANDLE hMutex) {
    DWORD waitResult = WaitForSingleObject(hMutex, 3000);
    if (waitResult == WAIT_OBJECT_0 || waitResult == WAIT_ABANDONED) {
        fstream file(_file, ios::in | ios::binary);
        if (file.is_open()) {
            file.read((char*)&bankPays, sizeof(bankPays));

            cout << "Номер счета: " << bankPays.accountNumber << endl;
            cout << "Текущий баланс: " << bankPays.balance << " руб." << endl;

            file.close();
        }

        ReleaseMutex(hMutex);
    } else cout << "Превышено время ожидания" << endl;
}

void Add(HANDLE hMutex) {
    int summa;
    cout << "Введите сумму пополнения: "; cin >> summa;

    if (summa < 0) {
        cout << "Сумма должна быть больше 0" << endl;
        return;
    }

    DWORD waitResult = WaitForSingleObject(hMutex, 3000);
    if (waitResult == WAIT_OBJECT_0 || waitResult == WAIT_ABANDONED) {
        fstream file(_file, ios::in | ios::out | ios::binary);
        if (file.is_open()) {
            file.read((char*)&bankPays, sizeof(bankPays));

            int bal_first = bankPays.balance;

            if (bankPays.balance >= 0 && summa > 0 && (bankPays.balance + summa) > 0) {
                bankPays.balance += summa;

                file.seekp(0, ios::beg);
                file.write((char*)&bankPays, sizeof(bankPays));

                string type = "Пополнение";
                string status = "Успешно";

                Log(GetCurrentProcessId(), bal_first, type, summa, bankPays.balance, status);

                cout << "Успешно | Новый баланс: " << bankPays.balance << " руб." << endl;
            }
            else {
                string type = "Пополнение";
                string status = "Недостаточно средств";

                Log(GetCurrentProcessId(), bal_first, type, summa, bal_first, status);

                cout << "Ошибка" << endl;
            }
            file.close();
        }
        ReleaseMutex(hMutex);
    }
    else {
        cout << "Превышено время ожидания" << endl;
    }
}

void Minus(HANDLE hMutex) {
    int summa;
    cout << "Введите сумму снятия: "; cin >> summa;

    if (summa < 0) {
        cout << "Сумма должна быть больше 0" << endl;
        return;
    }

    DWORD waitResult = WaitForSingleObject(hMutex, 3000);
    if (waitResult == WAIT_OBJECT_0 || waitResult == WAIT_ABANDONED) {
        fstream file(_file, ios::in | ios::out | ios::binary);
        if (file.is_open()) {
            file.read((char*)&bankPays, sizeof(bankPays));

            int bal_first = bankPays.balance;

            if (bankPays.balance >= summa) {
                bankPays.balance -= summa;

                file.seekp(0, ios::beg);
                file.write((char*)&bankPays, sizeof(bankPays));

                string type = "Снятие";
                string status = "Успешно";

                Log(GetCurrentProcessId(), bal_first, type, summa, bankPays.balance, status);

                cout << "Успешно | Новый баланс: " << bankPays.balance << " руб." << endl;
            }
            else {
                string type = "Снятие";
                string status = "Недостаточно средств";

                Log(GetCurrentProcessId(), bal_first, type, summa, bal_first, status);

                cout << "Недостаточно средств на счете" << endl;
            }
            file.close();
        }
        ReleaseMutex(hMutex);
    }
    else {
        cout << "Превышено время ожидания" << endl;
    }
}

void Twenty(HANDLE hMutex) {
    int first_bal_first = -1;
    int all_m = 0;
    int all_p = 0;
    for (int i = 0; i < 20; i++) {
        int summ = 100 + rand() % 901;                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                               
        bool type_ = rand() % 2 == 0;
        int pId = GetCurrentProcessId();

        DWORD waitResult = WaitForSingleObject(hMutex, 3000);
        if (waitResult == WAIT_OBJECT_0 || waitResult == WAIT_ABANDONED) {
            fstream file(_file, ios::in | ios::out | ios::binary);
            if (file.is_open()) {
                file.read((char*)&bankPays, sizeof(bankPays));

                if (first_bal_first == -1) first_bal_first = bankPays.balance;

                int bal_first = bankPays.balance;
                string status = "Успешно";
                string type;

                if (type_ == true) type = "Пополнение";
                else type = "Снятие";

                if (type_) {
                    if (bankPays.balance >= 0 && summ > 0 && (bankPays.balance + summ) > 0) {
                        bankPays.balance += summ;
                        all_p += summ;
                    }
                    else status = "Ошибка диапазона";
                }

                else {
                    if (bankPays.balance >= summ) {
                        bankPays.balance -= summ;
                        all_m += summ;
                    }
                    else status = "Недостаточно средств";
                }

                if (status == "Успешно") {
                    file.seekp(0, ios::beg);
                    file.write((char*)&bankPays, sizeof(bankPays));
                }
                Log(pId, bal_first, type, summ, bankPays.balance, status);

                cout << "PID: " << pId << " | " << type << ": " << summ << " | Баланс: " << bankPays.balance << " | " << status << endl;

                file.close();
            }

            ReleaseMutex(hMutex);
        }
        else cout << "PID: " << pId << " | Операция " << i + 1 << " отменена" << endl;
        Sleep(100 + rand() % 401);
    }
    cout << "Автоматическое выполнение завершено" << endl;
    cout << "Начальный баланс: " << first_bal_first << endl;
    cout << "Общее пополнение: " << all_p << endl;
    cout << "Общее вычитание: " << all_m << endl;
}

void PrintInfo() {
    cout << "1. Просмотр баланса" << endl;
    cout << "2. Пополнение" << endl;
    cout << "3. Снятие средств" << endl;
    cout << "4. 20 операций" << endl;
    cout << "5. Выход" << endl;
    cout << "Выберите действие: ";
}

int main()
{
    setlocale(LC_ALL, "Russian");
    srand(time(0));

    ifstream file(_file, ios::binary);
    if (!file.is_open()) CreatFile();
    file.close();

    HANDLE hMutex = CreateMutex(NULL, FALSE, L"Local\\GaitovMutex");
    if (hMutex == NULL) {
        cout << "Ошибка при создании" << endl;
        return GetLastError();
    }

    int vibor;
    do {
        PrintInfo();
        cin >> vibor;

        switch (vibor) {
        case 1:
            Bal(hMutex);
            break;
        case 2:
            Add(hMutex);
            break;
        case 3:
            Minus(hMutex);
            break;
        case 4:
            Twenty(hMutex);
            break;
        case 5:
            cout << "Выход из программы" << endl;
            break;
        default:
            cout << "Некорректный выбор" << endl;
        }
    } while (vibor != 5);

    CloseHandle(hMutex);

    return 0;
}
