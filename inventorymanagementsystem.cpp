#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <iomanip>
using namespace std;

// Base class
class Transaction {
public:
    virtual void recordTransaction(ofstream &logFile) = 0; // pure virtual (polymorphism)
    virtual ~Transaction() {}
};

// Product class
class Product {
    int id;
    string name;
    int quantity;
    double price;

public:
    Product() {}
    Product(int i, string n, int q, double p) {
        id = i;
        name = n;
        quantity = q;
        price = p;
    }

    void display() const {
        cout << left << setw(8) << id
             << setw(15) << name
             << setw(10) << quantity
             << setw(10) << fixed << setprecision(2) << price << endl;
    }

    int getId() const { return id; }
    string getName() const { return name; }
    int getQuantity() const { return quantity; }
    double getPrice() const { return price; }

    void setQuantity(int q) { quantity = q; }
};

// Derived classes for polymorphism
class Purchase : public Transaction {
    int productId;
    int quantity;

public:
    Purchase(int id, int q) : productId(id), quantity(q) {}
    void recordTransaction(ofstream &logFile) override {
        logFile << "Purchase: Product ID " << productId << " | Quantity: " << quantity << "\n";
    }
};

class Sale : public Transaction {
    int productId;
    int quantity;

public:
    Sale(int id, int q) : productId(id), quantity(q) {}
    void recordTransaction(ofstream &logFile) override {
        logFile << "Sale: Product ID " << productId << " | Quantity: " << quantity << "\n";
    }
};

// Save inventory data to file
void saveToFile(const vector<Product> &products) {
    ofstream file("inventory.txt");
    for (auto &p : products) {
        file << p.getId() << " " << p.getName() << " "
             << p.getQuantity() << " " << p.getPrice() << "\n";
    }
    file.close();
}

// Load inventory from file
vector<Product> loadFromFile() {
    vector<Product> products;
    ifstream file("inventory.txt");
    int id, qty;
    string name;
    double price;

    while (file >> id >> name >> qty >> price) {
        products.push_back(Product(id, name, qty, price));
    }
    file.close();
    return products;
}

// Log transactions to file
void logTransaction(Transaction *t) {
    ofstream logFile("transactions.txt", ios::app);
    if (logFile) {
        t->recordTransaction(logFile);
    }
    logFile.close();
}

int main() {
    vector<Product> products = loadFromFile();
    int choice;

    do {
        cout << "\n======= INVENTORY MANAGEMENT SYSTEM =======\n";
        cout << "1. Add Product\n";
        cout << "2. Display All Products\n";
        cout << "3. Purchase Product\n";
        cout << "4. Sell Product\n";
        cout << "5. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        if (choice == 1) {
            int id, qty;
            string name;
            double price;
            cout << "Enter Product ID: ";
            cin >> id;
            cout << "Enter Product Name (no spaces): ";
            cin >> name;
            cout << "Enter Quantity: ";
            cin >> qty;
            cout << "Enter Price: ";
            cin >> price;
            products.push_back(Product(id, name, qty, price));
            saveToFile(products);
            cout << "? Product added successfully!\n";
        }

        else if (choice == 2) {
            if (products.empty()) {
                cout << "No products available.\n";
            } else {
                cout << left << setw(8) << "ID" << setw(15) << "Name"
                     << setw(10) << "Qty" << setw(10) << "Price\n";
                cout << "-----------------------------------------\n";
                for (auto &p : products) p.display();
            }
        }

        else if (choice == 3 || choice == 4) {
            int id, qty;
            cout << "Enter Product ID: ";
            cin >> id;
            cout << "Enter Quantity: ";
            cin >> qty;
            bool found = false;

            for (auto &p : products) {
                if (p.getId() == id) {
                    found = true;
                    if (choice == 3) { // Purchase
                        p.setQuantity(p.getQuantity() + qty);
                        saveToFile(products);
                        Purchase purchase(id, qty);
                        logTransaction(&purchase);
                        cout << "? Stock increased.\n";
                    } else { // Sale
                        if (p.getQuantity() >= qty) {
                            p.setQuantity(p.getQuantity() - qty);
                            saveToFile(products);
                            Sale sale(id, qty);
                            logTransaction(&sale);
                            cout << "? Sale recorded.\n";
                        } else {
                            cout << "? Not enough stock!\n";
                        }
                    }
                    break;
                }
            }
            if (!found) cout << "? Product not found.\n";
        }

        else if (choice == 5) {
            cout << "Saving data and exiting...\n";
            saveToFile(products);
        }

        else {
            cout << "Invalid choice! Try again.\n";
        }

    } while (choice != 5);

    return 0;
}
