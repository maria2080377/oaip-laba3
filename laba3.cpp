#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;

void poisk() {    // функция поиска
    string newname;
    cout << "Введите товар для поиска: ";
    cin >> newname;
    ifstream file("products.txt");
    string name;
    double price;
    int quantity;
    bool flag = false;

    while (file >> name >> price >> quantity) {
        if (newname == name) {
            cout << "Найден продукт: " << name << ", цена: " << price << ", количество: " << quantity << endl;
            flag = true;
            break;
        }
    }

    if (flag == false) {
        cout << "Продукт не найден" << endl;
    }
    file.close();
}



void sor() {      //сортировка
    ifstream file("products.txt");
    vector<string> vec;
    string line;

    while (getline(file, line)) {
        vec.push_back(line);
    }
    file.close();

    sort(vec.begin(), vec.end(), [](string a, string b) {       
        double priceA = stod(a.substr(a.find(' ') + 1));
        double priceB = stod(b.substr(b.find(' ') + 1));
        return priceA < priceB;
        });

    ofstream outfile("products.txt");
    for (int i = 0; i < vec.size(); i++) {
        outfile << vec[i] << endl;
    }
    outfile.close();
    cout << "Продукты отсортированы по цене" << endl;
}



void dobav() {     //функция добавлени нового продукта
    ofstream outfile("products.txt", ios::app);
    string name;
    double price;
    int quantity;
    cin.ignore();

    cout << "Название продукта: ";
    getline(cin, name);
    

    cout << "Цена: ";
    cin >> price;

    cout << "Количество: ";
    cin >> quantity;
    outfile << name << " " << price << " " << quantity << endl;
    cout << "Новый продукт добавлен";

    outfile.close();
}



void usl(double maxprice) {      //поиск по условию
    ifstream file("products.txt");
    vector <string> v;
    string line;
    while (getline(file, line)) {
        v.push_back(line);
    }
    file.close();
    for_each(v.begin(), v.end(), [maxprice](string a) {
        double price = stod(a.substr(a.find(' ') + 1));
        if (price<=maxprice) {
            cout << "Продукт, удовлетворяющиq условию: " << a << endl;
        }
        });


}



int main() {
    setlocale(LC_ALL, "RU");

    
    ofstream outFile("products.txt"); 
    if (outFile.is_open()) {
        cout << "Введите информацию о продуктах (для завершения введите пустую строку в названии)\n";
        
        while (true) {
            string name;
            double price;
            int quantity;

            cout << "Название продукта: ";
            getline(cin, name);

            if (name == "") {
                break;
            }

            cout << "Цена: ";
            cin >> price;

            cout << "Количество: ";
            cin >> quantity;

            cin.ignore(); 
            outFile << name << " " << price << " " << quantity << endl;

            cout << "Продукт добавлен в файл" << endl;
        }

        outFile.close();
        cout << "Данные сохранены в файл" << endl;
    }
    else {
        cerr << "Ошибка открытия файла" << endl;
        return 1;
    }

    

    int vibor;
    do {
        cout << "1. Добавить новый продукт" << endl;
        cout << "2. Поиск продукта" << endl;
        cout << "3. Сортировка продуктов" << endl;
        cout << "4. Вывод данных по запросу" << endl;
        cout << "0. Завершить программу" << endl;
        cout << "Введите ваш выбор: ";
        cin >> vibor;
        switch (vibor) {
            case 1:
                dobav();
                break;
            case 2:
                poisk();
                break;
            case 3:
                sor();
                break;
            case 4:
                double maxprice;
                cout << "Введите максимальную цену: ";
                cin >> maxprice;
                usl(maxprice);
                break;
            case 0:
                cout << "Программа завершена";
                break;
            default:
                cout << "Неверный выбор, попробуйте снова" << endl;
        }
        

    }
    while (vibor != 0);

    return 0;
}