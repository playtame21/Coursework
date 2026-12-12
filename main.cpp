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

// Функция почасового моделирования теплового режима за 7 суток (168 часов)
SimResult runSimulation(double threshold, double lossRate, double tOut, bool printDebug = false) {
    const int TOTAL_HOURS = 168;
    double tRoom = 20.0;
    double minTemp = 0.0;
    double sumTemp = 0.0;
    int coldHours = 0;
    double energy = 0.0;

    if (printDebug) {
        cout << "--- Контрольный расчёт первых 3 часов (Порог: " << threshold
            << " C, Потери: " << lossRate * 100 << "%, Улица: " << tOut << " C) ---\n";
    }

    for (int hour = 1; hour <= TOTAL_HOURS; ++hour) {
        bool heaterOn = (tRoom < threshold);
        double deltaLoss = lossRate * (tOut - tRoom);
        double deltaHeat = heaterOn ? 3.0 : 0.0;

        tRoom = tRoom + deltaLoss + deltaHeat;

        if (heaterOn) {
            energy += 2.0;
        }
        if (hour == 1 || tRoom < minTemp) {
            minTemp = tRoom;
        }
        if (tRoom < 18.0) {
            coldHours++;
        }
        sumTemp += tRoom;

        if (printDebug && hour <= 3) {
            cout << "Час " << hour << ": Обогреватель " << (heaterOn ? "ВКЛ " : "ВЫКЛ")
                << " | T_комн = " << fixed << setprecision(2) << tRoom
                << " C | Расход с начала = " << energy << " кВт*ч\n";
        }
    }

    if (printDebug) {
        cout << string(76, '-') << "\n\n";
    }

    return { threshold, lossRate * 100.0, tOut, minTemp, sumTemp / TOTAL_HOURS, coldHours, energy };
}

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    vector<double> thresholds = { 18.0, 20.0, 22.0 };
    vector<double> lossRates = { 0.05, 0.10 };
    vector<double> outsideTemps = { -10.0, 0.0, 10.0 };

    // Выполнение контрольного примера для проверки корректности работы программы
    runSimulation(20.0, 0.10, -10.0, true);

    // Проведение 18 вычислительных экспериментов
    vector<SimResult> results;
    for (double th : thresholds) {
        for (double lr : lossRates) {
            for (double tout : outsideTemps) {
                results.push_back(runSimulation(th, lr, tout));
            }
        }
    }

    // Вывод сводной таблицы в консоль
    cout << left << setw(10) << "Порог(C)"
        << setw(12) << "Потери(%)"
        << setw(11) << "Улица(C)"
        << setw(12) << "T_мин(C)"
        << setw(12) << "T_ср(C)"
        << setw(14) << "Хол.часы(<18)"
        << setw(14) << "Энергия(кВт*ч)" << "\n";
    cout << string(85, '-') << "\n";

    for (const auto& r : results) {
        cout << fixed << setprecision(2)
            << setw(10) << r.threshold
            << setw(12) << r.lossRate
            << setw(11) << r.tOut
            << setw(12) << r.minTemp
            << setw(12) << r.avgTemp
            << setw(14) << r.coldHours
            << setw(14) << r.energy << "\n";
    }

    return 0;
}