#include <iostream>
#include <iomanip>
#include <fstream>
#include <cstring>
using namespace std;

const int MAX_PRODUCTS = 100;
const int LOW_STOCK_LIMIT = 5;
const char FILE_NAME[] = "inventory.txt";

struct Product {
    int id;
    char name[50];
    int quantity;
    float price;
};

Product inventory[MAX_PRODUCTS];
int productCount = 0;

int findProductIndexById(int id) {
    for (int i = 0; i < productCount; i++) {
        if (inventory[i].id == id) {
            return i;
        }
    }
    return -1;
}

void loadFromFile() {
    ifstream inFile(FILE_NAME);
    if (!inFile) {
        return;
    }

    productCount = 0;
    while (productCount < MAX_PRODUCTS &&
           inFile >> inventory[productCount].id) {
        inFile.ignore();
        inFile.getline(inventory[productCount].name, 50, '|');
        inFile >> inventory[productCount].quantity >> inventory[productCount].price;
        inFile.ignore(1000, '\n');
        productCount++;
    }
    inFile.close();
}

void saveToFile() {
    ofstream outFile(FILE_NAME);
    for (int i = 0; i < productCount; i++) {
        outFile << inventory[i].id << ' '
                << inventory[i].name << '|'
                << inventory[i].quantity << ' '
                << inventory[i].price << endl;
    }
    outFile.close();
}

void addProduct() {
    if (productCount >= MAX_PRODUCTS) {
        cout << "Inventory is full. Cannot add more products.\n";
        return;
    }

    Product newProduct;

    cout << "\nEnter Product ID: ";
    cin >> newProduct.id;
    cin.ignore();

    if (findProductIndexById(newProduct.id) != -1) {
        cout << "Product ID already exists.\n";
        return;
    }

    cout << "Enter Product Name: ";
    cin.getline(newProduct.name, 50);

    cout << "Enter Quantity: ";
    cin >> newProduct.quantity;
    if (newProduct.quantity < 0) {
        cout << "Invalid quantity.\n";
        return;
    }

    cout << "Enter Price: ";
    cin >> newProduct.price;
    if (newProduct.price < 0) {
        cout << "Invalid price.\n";
        return;
    }

    inventory[productCount] = newProduct;
    productCount++;
    cout << "Product added successfully.\n";
}

void viewProducts() {
    if (productCount == 0) {
        cout << "No products found in inventory.\n";
        return;
    }

    cout << "\n================ Inventory List ===========================\n";
    cout << left << setw(10) << "ID"
         << setw(25) << "Name"
         << setw(12) << "Quantity"
         << setw(12) << "Price"
         << setw(12) << "Value" << endl;
    cout << "----------------------------------------------------------\n";

    for (int i = 0; i < productCount; i++) {
        float value = inventory[i].quantity * inventory[i].price;
        cout << left << setw(10) << inventory[i].id
             << setw(25) << inventory[i].name
             << setw(12) << inventory[i].quantity
             << setw(12) << inventory[i].price
             << setw(12) << value << endl;
    }
}

void searchProduct() {
    int searchId;
    cout << "Enter Product ID to search: ";
    cin >> searchId;

    int index = findProductIndexById(searchId);
    if (index == -1) {
        cout << "Product not found.\n";
        return;
    }

    cout << "\nProduct found:\n";
    cout << "ID: " << inventory[index].id << endl;
    cout << "Name: " << inventory[index].name << endl;
    cout << "Quantity: " << inventory[index].quantity << endl;
    cout << "Price: " << inventory[index].price << endl;
}

void updateStock() {
    int updateId;
    int newQuantity;
    cout << "Enter Product ID to update stock: ";
    cin >> updateId;

    int index = findProductIndexById(updateId);
    if (index == -1) {
        cout << "Product not found.\n";
        return;
    }

    cout << "Current Quantity: " << inventory[index].quantity << endl;
    cout << "Enter New Quantity: ";
    cin >> newQuantity;

    if (newQuantity < 0) {
        cout << "Invalid quantity.\n";
        return;
    }

    inventory[index].quantity = newQuantity;
    cout << "Stock updated successfully.\n";
}

void lowStockAlert() {
    bool found = false;
    cout << "\nProducts with low stock (quantity < " << LOW_STOCK_LIMIT << "):\n";
    for (int i = 0; i < productCount; i++) {
        if (inventory[i].quantity < LOW_STOCK_LIMIT) {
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

void deleteProduct() {
    int deleteId;
    cout << "Enter Product ID to delete: ";
    cin >> deleteId;

    int index = findProductIndexById(deleteId);
    if (index == -1) {
        cout << "Product not found.\n";
        return;
    }

    for (int i = index; i < productCount - 1; i++) {
        inventory[i] = inventory[i + 1];
    }
    productCount--;
    cout << "Product deleted successfully.\n";
}

void totalInventoryValue() {
    float totalValue = 0;
    for (int i = 0; i < productCount; i++) {
        totalValue += inventory[i].quantity * inventory[i].price;
    }
    cout << "Total inventory value: " << totalValue << endl;
}

int main() {
    loadFromFile();
    int choice;

    do {
        cout << "\n===== Inventory Management System =====\n";
        cout << "1. Add Product\n";
        cout << "2. View Products\n";
        cout << "3. Search Product\n";
        cout << "4. Update Stock\n";
        cout << "5. Low Stock Alert\n";
        cout << "6. Delete Product\n";
        cout << "7. Total Inventory Value\n";
        cout << "8. Save and Exit\n";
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
                deleteProduct();
                break;
            case 7:
                totalInventoryValue();
                break;
            case 8:
                saveToFile();
                cout << "Data saved successfully. Exiting program...\n";
                break;
            default:
                cout << "Invalid choice. Please try again.\n";
        }
    } while (choice != 8);

    return 0;
}
