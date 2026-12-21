#include <iostream>
#include <iomanip>
#include <string>
#include <windows.h>

using namespace std;

const double MIN_MONEY = 0.0;
const double MAX_MONEY = 1e12;
const double MIN_UNITS = 1.0;
const double MAX_UNITS = 1e9;

double read_number(string prompt, double min_value, double max_value)
{
    double value;

    while (true)
    {
        cout << prompt;
        cin >> value;

        if (cin.fail())
        {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Ошибка: нужно ввести число!" << endl;
            continue;
        }

        if (value < min_value || value > max_value)
        {
            cout << "Ошибка: число должно быть от "
                 << (long long)min_value << " до "
                 << (long long)max_value << "!" << endl;
            continue;
        }

        return value;
    }
}

int main()
{
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    cout << "Калькулятор себестоимости продукции" << endl;

    double material = read_number("Материальные затраты, руб.: ", MIN_MONEY, MAX_MONEY);
    double salary   = read_number("Оплата труда, руб.: ",         MIN_MONEY, MAX_MONEY);
    double amort    = read_number("Амортизация, руб.: ",          MIN_MONEY, MAX_MONEY);
    double other    = read_number("Прочие затраты, руб.: ",       MIN_MONEY, MAX_MONEY);

    double total = material + salary + amort + other;

    if (total == 0.0)
    {
        cout << "Ошибка: все затраты равны 0, расчёт невозможен." << endl;
        return 0;
    }

    double quantity = read_number("Количество единиц продукции: ", MIN_UNITS, MAX_UNITS);
    double price    = read_number("Цена реализации единицы, руб.: ", MIN_MONEY, MAX_MONEY);

    double unit_cost = total / quantity;

    cout << endl << "--- Результат ---" << endl;
    cout << fixed;
    cout << setprecision(0);
    cout << "Себестоимость: " << total << endl;
    cout << setprecision(2);
    cout << "Себестоимость единицы: " << unit_cost << endl;

    if (price > 0.0)
    {
        double margin = (price - unit_cost) / price * 100.0;
        cout << "Маржинальность: " << margin << "%" << endl;
    }
    else
    {
        cout << "Маржинальность: не определена (цена равна 0)" << endl;
    }

    cout << "Структура затрат:" << endl;
    cout << "  Материальные затраты: " << material / total * 100.0 << "%" << endl;
    cout << "  Оплата труда: "         << salary   / total * 100.0 << "%" << endl;
    cout << "  Амортизация: "          << amort    / total * 100.0 << "%" << endl;
    cout << "  Прочие затраты: "       << other    / total * 100.0 << "%" << endl;

    return 0;
}
