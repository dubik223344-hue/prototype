#include <iostream>
#include <fstream>

using namespace std;

struct Product {
    char name[100];
    char maker[100];
    float price;
    char group[100];
    char date[100];
    char expire[100];
};

void addProduct();
void showProduct();
void deleteProduct();
void searchByName();
void searchByMaker();
void searchByPrice();
void searchByGroup();
void replaceProduct();
void sortByPrice();
void sortByGroup();

int main() {
    int choice;

    do {
        cout << "warehouse " << endl;
        cout << "1. Add product" << endl;
        cout << "2. Show all products" << endl;
        cout << "3. Delete product" << endl;
        cout << "4. Replace product" << endl;
        cout << "5. Search by name" << endl;
        cout << "6. Search by maker" << endl;
        cout << "7. Search by price" << endl;
        cout << "8. Search by group" << endl;
        cout << "9. Sort by price" << endl;
        cout << "10. Sort by group" << endl;
        cout << "0. Exit" << endl;
        cout << "Your choice: ";

        cin >> choice;

        switch (choice) {
        case 1: addProduct(); break;
        case 2: showProduct(); break;
        case 3: deleteProduct(); break;
        case 4: replaceProduct(); break;
        case 5: searchByName(); break;
        case 6: searchByMaker(); break;
        case 7: searchByPrice(); break;
        case 8: searchByGroup(); break;
        case 9: sortByPrice(); break;
        case 10: sortByGroup(); break;
        case 0: cout << "exit\n"; break;
        default: cout << "incorrect input" << endl;
        }

    } while (choice != 0);

    return 0;
}

void addProduct() {
    char prod[6][100];
    float price;

    ofstream file("warehouse.txt", ios::app);
    cout << "name: ";
    cin >> prod[0];
    cout << "maker: ";
    cin >> prod[1];
    cout << "price: ";
    cin >> price;
    cout << "group: ";
    cin >> prod[2];
    cout << "fate: ";
    cin >> prod[3];
    cout << "rxpire: ";
    cin >> prod[4];

    file << prod[0] << " "
        << prod[1] << " "
        << price << " "
        << prod[2] << " "
        << prod[3] << " "
        << prod[4] << endl;

    file.close();

    cout << "added " << endl;
}

void showProduct() {
    char prod[6][100];
    float price;
    ifstream file("warehouse.txt");
    while (file >> prod[0] >> prod[1] >> price
        >> prod[2] >> prod[3] >> prod[4]) {
        cout << prod[0] << " "
            << prod[1] << " "
            << price << " "
            << prod[2] << " "
            << prod[3] << " "
            << prod[4] << endl;
    }
    file.close();
}

void deleteProduct() {
    Product prod;
    char name[100];

    cout << "enter name for delition ";
    cin >> name;

    ifstream file("warehouse.txt");
    ofstream temp("temp.txt");

    while (file >> prod.name >> prod.maker >> prod.price
        >> prod.group >> prod.date >> prod.expire) {

        if (strcmp(name, prod.name) != 0) {
            temp << prod.name << " "
                << prod.maker << " "
                << prod.price << " "
                << prod.group << " "
                << prod.date << " "
                << prod.expire << endl;
        }
    }

    file.close();
    temp.close();

    remove("warehouse.txt");
    rename("temp.txt", "warehouse.txt");

    cout << "Deleted successfully\n";
}

void replaceProduct() {
    Product prod;
    char name[100];

    cout << "enter name for replace: ";
    cin >> name;

    ifstream file("warehouse.txt");
    ofstream temp("temp.txt");

    while (file >> prod.name >> prod.maker >> prod.price
        >> prod.group >> prod.date >> prod.expire) {

        if (strcmp(name, prod.name) == 0) {
            cout << "new name: ";
            cin >> prod.name;
            cout << "maker: ";
            cin >> prod.maker;
            cout << "price: ";
            cin >> prod.price;
            cout << "group: ";
            cin >> prod.group;
            cout << "date: ";
            cin >> prod.date;
            cout << "expire: ";
            cin >> prod.expire;
        }
        temp << prod.name << " "
            << prod.maker << " "
            << prod.price << " "
            << prod.group << " "
            << prod.date << " "
            << prod.expire << endl;
    }
    file.close();
    temp.close();

    remove("warehouse.txt");
    rename("temp.txt", "warehouse.txt");

    cout << "replaced successfully" << endl;
}

void searchByName() {
    Product prod;
    char name[100];

    cout << "enter name: ";
    cin >> name;

    ifstream file("warehouse.txt");

    while (file >> prod.name >> prod.maker >> prod.price
        >> prod.group >> prod.date >> prod.expire) {

        if (strcmp(name, prod.name) == 0) {
            cout << prod.name << " " << prod.price << endl;
        }
    }

    file.close();
}

void searchByMaker() {
    Product prod;
    char maker[100];

    cout << "enter maker: ";
    cin >> maker;

    ifstream file("warehouse.txt");

    while (file >> prod.name >> prod.maker >> prod.price
        >> prod.group >> prod.date >> prod.expire) {

        if (strcmp(maker, prod.maker) == 0) {
            cout << prod.name << " "
                << prod.maker << endl;
        }
    }

    file.close();
}

void searchByPrice() {
    Product prod;
    float price;

    cout << "enter price: ";
    cin >> price;

    ifstream file("warehouse.txt");

    while (file >> prod.name >> prod.maker >> prod.price
        >> prod.group >> prod.date >> prod.expire) {

        if (prod.price == price) {
            cout << prod.name << " " << prod.price << endl;
        }
    }

    file.close();
}

void searchByGroup() {
    Product prod;
    char group[100];

    cout << "enter group: ";
    cin >> group;

    ifstream file("warehouse.txt");

    while (file >> prod.name >> prod.maker >> prod.price
        >> prod.group >> prod.date >> prod.expire) {

        if (strcmp(group, prod.group) == 0) {
            cout << prod.name << " " << prod.group << endl;
        }
    }

    file.close();
}

void sortByPrice() {
    Product prod[100];
    int n = 0;

    ifstream file("warehouse.txt");

    while (file >> prod[n].name >> prod[n].maker >> prod[n].price
        >> prod[n].group >> prod[n].date >> prod[n].expire) {
        n++;
    }

    file.close();

    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1; j++) {

            if (prod[j].price > prod[j + 1].price) {
                Product t = prod[j];
                prod[j] = prod[j + 1];
                prod[j + 1] = t;
            }
        }
    }

    cout << "sorted by price" << endl;

    for (int i = 0; i < n; i++) {
        cout << prod[i].name << " "
            << prod[i].price << endl;
    }
}

void sortByGroup() {
    Product prod[100];
    int n = 0;

    ifstream file("warehouse.txt");

    while (file >> prod[n].name >> prod[n].maker >> prod[n].price
        >> prod[n].group >> prod[n].date >> prod[n].expire) {
        n++;
    }

    file.close();

    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1; j++) {

            if (strcmp(prod[j].group, prod[j + 1].group) > 0) {
                Product t = prod[j];
                prod[j] = prod[j + 1];
                prod[j + 1] = t;
            }
        }
    }

    cout << "sorted by group" << endl;

    for (int i = 0; i < n; i++) {
        cout << prod[i].name << " "
            << prod[i].group << endl;
    }
}