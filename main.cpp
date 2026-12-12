#include <iostream>
#include <vector>
#include <iomanip>
#include <string>
#include <windows.h>

using namespace std;

// Структура для хранения входных параметров и итоговых показателей одного эксперимента
struct SimResult {
    double threshold;
    double lossRate;
    double tOut;
    double minTemp;
    double avgTemp;
    int coldHours;
    double energy;
};

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    cout << "Моделирование системы автоматического отопления\n";

    return 0;
}