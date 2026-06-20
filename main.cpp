#include <iostream>
using namespace std;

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
                cout << "Add Product feature will be implemented.\n";
                break;
            case 2:
                cout << "View Products feature will be implemented.\n";
                break;
            case 3:
                cout << "Search Product feature will be implemented.\n";
                break;
            case 4:
                cout << "Update Stock feature will be implemented.\n";
                break;
            case 5:
                cout << "Low Stock Alert feature will be implemented.\n";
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
