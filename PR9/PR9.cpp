#include <iostream>
#include <iomanip>
#include <sstream>
#include <fstream>
using namespace std;
/*
Вариант 26. / задание 9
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

    routes[0] = { "Поезд001", "Москва", "Владивосток", {8,0}, {15,4,2026}, {18,30}, {20,4,2026}, 15, train_type::passenger, speed_type::high_speed };
    routes[1] = { "Грузовой101", "Санкт-Петербург", "Владивосток", {5,0}, {10,4,2026}, {23,0}, {25,4,2026}, 35, train_type::freight, speed_type::regular };
    routes[2] = { "Ласточка202", "Казань", "Сочи", {9,30}, {20,4,2026}, {17,45}, {20,4,2026}, 8, train_type::passenger, speed_type::high_speed };
    routes[3] = { "Ремонтный303", "Екатеринбург", "Новороссийск", {7,15}, {5,5,2026}, {19,30}, {7,5,2026}, 6, train_type::repair, speed_type::regular };
    routes[4] = { "Товарный404", "Новосибирск", "Севастополь", {6,0}, {1,5,2026}, {20,0}, {5,5,2026}, 42, train_type::freight, speed_type::regular };
    routes[5] = { "Скорый505", "Ростов-на-Дону", "Геленджик", {10,0}, {12,5,2026}, {14,30}, {12,5,2026}, 10, train_type::passenger, speed_type::fast };
    routes[6] = { "Эшелон606", "Воронеж", "Севастополь", {4,0}, {15,5,2026}, {16,0}, {17,5,2026}, 25, train_type::military, speed_type::regular };
    routes[7] = { "Пожарный707", "Краснодар", "Новороссийск", {11,0}, {18,5,2026}, {13,0}, {18,5,2026}, 4, train_type::fire, speed_type::regular };
    routes[8] = { "Пассажирский808", "Челябинск", "Владивосток", {8,45}, {20,5,2026}, {19,15}, {24,5,2026}, 18, train_type::passenger, speed_type::fast };
    routes[9] = { "Грузовой909", "Омск", "Калининград", {3,30}, {25,5,2026}, {22,30}, {29,5,2026}, 38, train_type::freight, speed_type::regular };
    routes[10] = { "Премиум1010", "Нижний Новгород", "Сочи", {7,0}, {1,6,2026}, {17,0}, {1,6,2026}, 20, train_type::passenger, speed_type::high_speed };
    routes[11] = { "Товарный1111", "Самара", "Владивосток", {2,0}, {5,6,2026}, {23,59}, {11,6,2026}, 45, train_type::freight, speed_type::regular };
    routes[12] = { "Ремонтный1212", "Уфа", "Калининград", {9,0}, {10,6,2026}, {20,0}, {14,6,2026}, 5, train_type::repair, speed_type::regular };
    routes[13] = { "Пассажирский1313", "Пермь", "Севастополь", {6,30}, {15,6,2026}, {18,30}, {18,6,2026}, 12, train_type::passenger, speed_type::fast };
    routes[14] = { "Грузовой1414", "Волгоград", "Новороссийск", {1,0}, {20,6,2026}, {22,0}, {21,6,2026}, 30, train_type::freight, speed_type::regular };
    routes[15] = { "Военный1515", "Красноярск", "Севастополь", {5,15}, {25,6,2026}, {17,45}, {28,6,2026}, 22, train_type::military, speed_type::regular };
    routes[16] = { "Экспресс1616", "Саратов", "Геленджик", {10,30}, {1,7,2026}, {18,0}, {1,7,2026}, 9, train_type::passenger, speed_type::high_speed };
    routes[17] = { "Пожарный1717", "Тюмень", "Новороссийск", {12,0}, {5,7,2026}, {15,30}, {5,7,2026}, 3, train_type::fire, speed_type::regular };
    routes[18] = { "Товарный1818", "Барнаул", "Владивосток", {0,30}, {10,7,2026}, {21,30}, {16,7,2026}, 50, train_type::freight, speed_type::regular };
    routes[19] = { "Пассажирский1919", "Иркутск", "Ялта", {7,45}, {15,7,2026}, {20,15}, {19,7,2026}, 14, train_type::passenger, speed_type::fast };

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
            cout << "Данные обновлены." << endl << endl;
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

// Задание 10

// 10.1
// Чтение из текстового файла и обновление van_count
void uVanCount(Route* routes, int size, const string& filename) {
    ifstream fin(filename);
    if (!fin.is_open()) {
        cerr << "Ошибка: не удалось открыть файл " << filename << endl;
        return;
    }

    string name;
    int newCount; 
    while (fin >> name >> newCount) {  
        for (int i = 0; i < size; i++) {
            if (routes[i].route_name == name) {
                routes[i].van_count = newCount;
                cout << "Обновлено: " << name << " -> вагонов: " << newCount << endl;
                break;
            }
        }
    }
    fin.close();
}

// 10.2
// Запись массива структур в бинарный файл
void wRoutes(const string& filename, Route* routes, int size) {
    ofstream fout(filename, ios::binary | ios::out);
    if (!fout.is_open()) {
        cerr << "Ошибка: не удалось открыть файл для записи " << filename << endl;
        return;
    }

    fout.write((char*)&size, sizeof(size));

    for (int i = 0; i < size; i++) {
        size_t len = routes[i].route_name.length();
        fout.write((char*)&len, sizeof(len));
        fout.write(routes[i].route_name.c_str(), len);

        len = routes[i].outcome_name.length();
        fout.write((char*)&len, sizeof(len));
        fout.write(routes[i].outcome_name.c_str(), len);

        len = routes[i].income_name.length();
        fout.write((char*)&len, sizeof(len));
        fout.write(routes[i].income_name.c_str(), len);

        fout.write((char*)&routes[i].outcome_time, sizeof(ttime));
        fout.write((char*)&routes[i].outcome_date, sizeof(date));
        fout.write((char*)&routes[i].income_time, sizeof(ttime));
        fout.write((char*)&routes[i].income_date, sizeof(date));
        fout.write((char*)&routes[i].van_count, sizeof(int));
        fout.write((char*)&routes[i].type, sizeof(train_type));
        fout.write((char*)&routes[i].speed, sizeof(speed_type));
    }
    fout.close();
    cout << "Данные успешно записаны в бинарный файл " << filename << endl;
}

// Чтение массива структур из бинарного файла
Route* rRoutes(const string& filename, int& outSize) {
    ifstream fin(filename, ios::binary | ios::in);
    if (!fin.is_open()) {
        cerr << "Ошибка: не удалось открыть файл для чтения " << filename << endl;
        outSize = 0;
        return nullptr;
    }

    int size;
    fin.read((char*)&size, sizeof(size));
    outSize = size;

    Route* routes = new Route[size];

    for (int i = 0; i < size; i++) {
        size_t len;
        string temp;

        fin.read((char*)&len, sizeof(len));
        temp.resize(len);
        fin.read(&temp[0], len);
        routes[i].route_name = temp;

        fin.read((char*)&len, sizeof(len));
        temp.resize(len);
        fin.read(&temp[0], len);
        routes[i].outcome_name = temp;

        fin.read((char*)&len, sizeof(len));
        temp.resize(len);
        fin.read(&temp[0], len);
        routes[i].income_name = temp;

        fin.read((char*)&routes[i].outcome_time, sizeof(ttime));
        fin.read((char*)&routes[i].outcome_date, sizeof(date));
        fin.read((char*)&routes[i].income_time, sizeof(ttime));
        fin.read((char*)&routes[i].income_date, sizeof(date));
        fin.read((char*)&routes[i].van_count, sizeof(int));
        fin.read((char*)&routes[i].type, sizeof(train_type));
        fin.read((char*)&routes[i].speed, sizeof(speed_type));
    }
    fin.close();
    cout << "Данные успешно считаны из бинарного файла " << filename << endl;
    return routes;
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
    trainInfo(filtered, filteredSize, "Грузовой101");
    cout << endl;
    // Вывод 3 самых длинных пассажирских поездов
    longestPass(source, SIZE);
    cout << endl;
    // Изменение данных о маршруте
    changeRoute(source, SIZE, "Грузовой101");
    cout << endl;
    // Задание 10.1
    uVanCount(source, SIZE, "routes.txt");
    cout << endl;

    // Задание 10.2
    wRoutes("routes.bin", source, SIZE);
    int newSize;
    Route* routesFromBin = rRoutes("routes.bin", newSize);

    delete[] source;
    delete[] filtered;

    return 0;
}