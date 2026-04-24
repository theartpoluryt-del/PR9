#include <iostream>
#include <iomanip>
#include <sstream>
using namespace std;
/*
Вариант 26.
Определить структурный тип, описывающий расписание маршрутов электропоездов
(название маршрута, пункт отправления, пункт прибытия, время отправления, время
прибытия, количество вагонов, тип электропоезда: товарный, пассажирский,
ремонтный и др.). Заполнить структурный массив 20-ю записями. Переписать из
исходного массива в другой массив, информацию только о тех грузовых маршрутах,
что идут в приморские города. Затем новый массив отсортировать по количеству
вагонов. Вывести все данные по конкретному электропоезду. Вывести 3 самых
длинных пассажирских поезда. Реализовать функцию изменения данных о
маршруте. Реализовать вывод отфильтрованных данных в виде оберточной
функции.
*/

const int SIZE = 20;
enum class train_type { freight, passenger, repair, fire, military };
enum class speed_type { high_speed, fast, regular};

struct date {
    int d, m, y;
};

struct ttime {
    int h, m;
};

struct Route {
    string route_name;
    string outcome_name;
    string income_name;
    ttime outcome_time;
    date outcome_date;
    ttime income_time;
    date income_date;
    int van_count;
    train_type type;
    speed_type speed;
};

Route* init() {
    Route* routes = new Route[SIZE];

    routes[0] = { "Поезд 001", "Москва", "Владивосток", {8,0}, {15,4,2026}, {18,30}, {20,4,2026}, 15, train_type::passenger, speed_type::high_speed };
    routes[1] = { "Грузовой 101", "Санкт-Петербург", "Владивосток", {5,0}, {10,4,2026}, {23,0}, {25,4,2026}, 35, train_type::freight, speed_type::regular };
    routes[2] = { "Ласточка 202", "Казань", "Сочи", {9,30}, {20,4,2026}, {17,45}, {20,4,2026}, 8, train_type::passenger, speed_type::high_speed };
    routes[3] = { "Ремонтный 303", "Екатеринбург", "Новороссийск", {7,15}, {5,5,2026}, {19,30}, {7,5,2026}, 6, train_type::repair, speed_type::regular };
    routes[4] = { "Товарный 404", "Новосибирск", "Севастополь", {6,0}, {1,5,2026}, {20,0}, {5,5,2026}, 42, train_type::freight, speed_type::regular };
    routes[5] = { "Скорый 505", "Ростов-на-Дону", "Геленджик", {10,0}, {12,5,2026}, {14,30}, {12,5,2026}, 10, train_type::passenger, speed_type::fast };
    routes[6] = { "Эшелон 606", "Воронеж", "Севастополь", {4,0}, {15,5,2026}, {16,0}, {17,5,2026}, 25, train_type::military, speed_type::regular };
    routes[7] = { "Пожарный 707", "Краснодар", "Новороссийск", {11,0}, {18,5,2026}, {13,0}, {18,5,2026}, 4, train_type::fire, speed_type::regular };
    routes[8] = { "Пассажирский 808", "Челябинск", "Владивосток", {8,45}, {20,5,2026}, {19,15}, {24,5,2026}, 18, train_type::passenger, speed_type::fast };
    routes[9] = { "Грузовой 909", "Омск", "Калининград", {3,30}, {25,5,2026}, {22,30}, {29,5,2026}, 38, train_type::freight, speed_type::regular };
    routes[10] = { "Премиум 1010", "Нижний Новгород", "Сочи", {7,0}, {1,6,2026}, {17,0}, {1,6,2026}, 20, train_type::passenger, speed_type::high_speed };
    routes[11] = { "Товарный 1111", "Самара", "Владивосток", {2,0}, {5,6,2026}, {23,59}, {11,6,2026}, 45, train_type::freight, speed_type::regular };
    routes[12] = { "Ремонтный 1212", "Уфа", "Калининград", {9,0}, {10,6,2026}, {20,0}, {14,6,2026}, 5, train_type::repair, speed_type::regular };
    routes[13] = { "Пассажирский 1313", "Пермь", "Севастополь", {6,30}, {15,6,2026}, {18,30}, {18,6,2026}, 12, train_type::passenger, speed_type::fast };
    routes[14] = { "Грузовой 1414", "Волгоград", "Новороссийск", {1,0}, {20,6,2026}, {22,0}, {21,6,2026}, 30, train_type::freight, speed_type::regular };
    routes[15] = { "Военный 1515", "Красноярск", "Севастополь", {5,15}, {25,6,2026}, {17,45}, {28,6,2026}, 22, train_type::military, speed_type::regular };
    routes[16] = { "Экспресс 1616", "Саратов", "Геленджик", {10,30}, {1,7,2026}, {18,0}, {1,7,2026}, 9, train_type::passenger, speed_type::high_speed };
    routes[17] = { "Пожарный 1717", "Тюмень", "Новороссийск", {12,0}, {5,7,2026}, {15,30}, {5,7,2026}, 3, train_type::fire, speed_type::regular };
    routes[18] = { "Товарный 1818", "Барнаул", "Владивосток", {0,30}, {10,7,2026}, {21,30}, {16,7,2026}, 50, train_type::freight, speed_type::regular };
    routes[19] = { "Пассажирский 1919", "Иркутск", "Ялта", {7,45}, {15,7,2026}, {20,15}, {19,7,2026}, 14, train_type::passenger, speed_type::fast };

    return routes;
}

string zfill2(int number) {
    stringstream ss;
    ss << setw(2) << setfill('0') << number;
    return ss.str();
}

bool Near2SeaCity(const string city) {
    string SeaCities[] = { "Владивосток", "Сочи", "Новороссийск",
                              "Севастополь", "Геленджик", "Ялта", "Калининград" };

    for (int i = 0; i < 7; i++) {
        if (city == SeaCities[i]) return true;
    }
    return false;
}

int filterTrain(Route* source, Route* result) {
    int filteredSize = 0;
    for (int i = 0; i < SIZE; i++) {
        if (source[i].type == train_type::freight && Near2SeaCity(source[i].income_name)) {
            result[filteredSize] = source[i];
            filteredSize++;
        }
    }
    return filteredSize;
}


void bubbleSort(Route* arr, int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (arr[j].van_count > arr[j + 1].van_count) {
                Route temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}


void trainInfo(Route* arr, int size, const string& trainName) {
    for (int i = 0; i < size; i++) {
        if (arr[i].route_name == trainName) {
            cout << "=== Информация о маршруте ===" << endl;
            cout << "Название: " << arr[i].route_name << endl;
            cout << "Отправление: " << arr[i].outcome_name << " в "
                << arr[i].outcome_time.h << ":" << zfill2(arr[i].outcome_time.m)
                << " " << zfill2(arr[i].outcome_date.d) << "." << zfill2(arr[i].outcome_date.m)
                << "." << arr[i].outcome_date.y << endl;
            cout << "Прибытие: " << arr[i].income_name << " в "
                << arr[i].income_time.h << ":" << zfill2(arr[i].income_time.m)
                << " " << zfill2(arr[i].income_date.d) << "." << zfill2(arr[i].income_date.m)
                << "." << arr[i].income_date.y << endl;
            cout << "Количество вагонов: " << arr[i].van_count << endl;
            cout << "Тип поезда: ";
            switch (arr[i].type) {
            case train_type::freight: cout << "грузовой"; break;
            case train_type::passenger: cout << "пассажирский"; break;
            case train_type::repair: cout << "ремонтный"; break;
            case train_type::fire: cout << "пожарный"; break;
            case train_type::military: cout << "военный"; break;
            }
            cout << endl;
            return;
        }
    }
    cout << "Маршрут не найден." << endl;
}

void longestPass(Route* arr, int size) {
    Route* passengers = new Route[size];
    int passCount = 0;

    for (int i = 0; i < size; i++) {
        if (arr[i].type == train_type::passenger) {
            passengers[passCount] = arr[i];
            passCount++;
        }
    }

    bubbleSort(passengers, passCount);

    cout << "=== 3 самых длинных пассажирских поезда ===" << endl;
    int count = (passCount < 3) ? passCount : 3;
    for (int i = passCount - 1; i >= passCount - count; i--) {
        cout << passengers[i].route_name << " - " << passengers[i].van_count << " вагонов" << endl;
    }

    delete[] passengers;
}

void changeRoute(Route* arr, int size, const string& trainName) {
    for (int i = 0; i < size; i++) {
        if (arr[i].route_name == trainName) {
            cout << "Изменение маршрута: " << trainName << endl;
            cout << "Новое количество вагонов: ";
            cin >> arr[i].van_count;
            cout << "Новое время отправления (часы минуты): ";
            cin >> arr[i].outcome_time.h >> arr[i].outcome_time.m;
            cout << "Данные обновлены." << endl;
            trainInfo(arr, size, trainName);
            return;
        }
    }
    cout << "Маршрут не найден." << endl;
}

void filter(Route* arr, int size) {
    cout << "=== Отфильтрованные грузовые маршруты в приморские города ===" << endl;
    for (int i = 0; i < size; i++) {
        cout << arr[i].route_name << " | "
            << arr[i].outcome_name << " -> " << arr[i].income_name
            << " | Вагоны: " << arr[i].van_count << endl;
    }
}

int main() {
    setlocale(LC_ALL, "Russian");
    Route* source = init();
    Route* filtered = new Route[SIZE];

    // Фильтрация
    int filteredSize = filterTrain(source, filtered);

    // Сортировка пузырьком
    bubbleSort(filtered, filteredSize);

    // Вывод отфильтрованных данных (оберточная функция)
    filter(filtered, filteredSize);
    cout << endl;
    // Вывод информации о конкретном поезде
    trainInfo(filtered, filteredSize, "Грузовой 101");
    cout << endl;
    // Вывод 3 самых длинных пассажирских поездов
    longestPass(source, SIZE);
    cout << endl;
    // Изменение данных о маршруте
    changeRoute(source, SIZE, "Грузовой 101");

    delete[] source;
    delete[] filtered;

    return 0;
}