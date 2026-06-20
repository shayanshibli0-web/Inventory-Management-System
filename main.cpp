#include <iostream>
#include <iomanip>
#include <cstring>
using namespace std;

const int MAX_PRODUCTS = 100;

struct Product {
    int id;
    char name[50];
    int quantity;
    float price;
};

Product inventory[MAX_PRODUCTS];
int productCount = 0;

void addProduct() {
    if (productCount >= MAX_PRODUCTS) {
        cout << "Inventory is full. Cannot add more products.\n";
        return;
    }

    cout << "\nEnter Product ID: ";
    cin >> inventory[productCount].id;
    cin.ignore();

    cout << "Enter Product Name: ";
    cin.getline(inventory[productCount].name, 50);

    cout << "Enter Quantity: ";
    cin >> inventory[productCount].quantity;

    cout << "Enter Price: ";
    cin >> inventory[productCount].price;

    productCount++;
    cout << "Product added successfully.\n";
}

void viewProducts() {
    if (productCount == 0) {
        cout << "No products found in inventory.\n";
        return;
    }

    cout << "\n================ Inventory List ================\n";
    cout << left << setw(10) << "ID"
         << setw(25) << "Name"
         << setw(12) << "Quantity"
         << setw(10) << "Price" << endl;
    cout << "------------------------------------------------\n";

    for (int i = 0; i < productCount; i++) {
        cout << left << setw(10) << inventory[i].id
             << setw(25) << inventory[i].name
             << setw(12) << inventory[i].quantity
             << setw(10) << inventory[i].price << endl;
    }
}

void searchProduct() {
    int searchId;
    cout << "Enter Product ID to search: ";
    cin >> searchId;

    for (int i = 0; i < productCount; i++) {
        if (inventory[i].id == searchId) {
            cout << "\nProduct found:\n";
            cout << "ID: " << inventory[i].id << endl;
            cout << "Name: " << inventory[i].name << endl;
            cout << "Quantity: " << inventory[i].quantity << endl;
            cout << "Price: " << inventory[i].price << endl;
            return;
        }
    }

    cout << "Product not found.\n";
}

void updateStock() {
    int updateId;
    int newQuantity;
    cout << "Enter Product ID to update stock: ";
    cin >> updateId;

    for (int i = 0; i < productCount; i++) {
        if (inventory[i].id == updateId) {
            cout << "Current Quantity: " << inventory[i].quantity << endl;
            cout << "Enter New Quantity: ";
            cin >> newQuantity;
            inventory[i].quantity = newQuantity;
            cout << "Stock updated successfully.\n";
            return;
        }
    }

    cout << "Product not found.\n";
}

void lowStockAlert() {
    bool found = false;
    cout << "\nProducts with low stock (quantity < 5):\n";
    for (int i = 0; i < productCount; i++) {
        if (inventory[i].quantity < 5) {
            cout << "ID: " << inventory[i].id
                 << ", Name: " << inventory[i].name
                 << ", Quantity: " << inventory[i].quantity << endl;
            found = true;
        }
    }

    if (!found) {
        cout << "No low stock products found.\n";
    }
}

int main() {
    int choice;

    do {
        cout << "\n===== Inventory Management System =====\n";
        cout << "1. Add Product\n";
        cout << "2. View Products\n";
        cout << "3. Search Product\n";
        cout << "4. Update Stock\n";
        cout << "5. Low Stock Alert\n";
        cout << "6. Save and Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                addProduct();
                break;
            case 2:
                viewProducts();
                break;
            case 3:
                searchProduct();
                break;
            case 4:
                updateStock();
                break;
            case 5:
                lowStockAlert();
                break;
            case 6:
                cout << "Exiting program...\n";
                break;
            default:
                cout << "Invalid choice. Please try again.\n";
        }
    } while (choice != 6);

    return 0;
}
