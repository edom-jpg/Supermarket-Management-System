#include <iostream>
#include <string>
#include <fstream>
#include <iomanip>
#include <ctime>

using namespace std;

// Account structure for user authenticationcan
struct Account {
    string username;
    string password;
    bool isAdmin;
};

// Global accounts storage (using array instead of vector)
Account accounts[] = {{"admin", "admin123", true}};
const int MAX_ACCOUNTS = 1;

// Product structure for linked list
struct Product {
    int id;
    string name;
    string brand;
    string category;
    double price;
    int quantity;
    string unit;
    string dateTimeAdded;
    Product* next;
    Product* prev;
};

// Get current timestamp
string getCurrentDateTime() {
    time_t now = time(0);
    char buf[80];
    strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", localtime(&now));
    return string(buf);
}

// Supermarket System class
class SupermarketSystem {
private:
    Product* start;
    Product* end;
    int productCount;
    int nextID;

void insertProduct(int id, string name, string brand, string category,
                   double price, int quantity, string unit, string dateTime) {
    Product* newProduct = new Product{id, name, brand, category, price, quantity, unit, dateTime, NULL, NULL};

    // Sort by NAME only
    if (start == NULL || name < start->name) {
        newProduct->next = start;
        if (start != NULL) start->prev = newProduct;
        start = newProduct;
        if (end == NULL) end = newProduct;
    } else {
        Product* temp = start;
        while (temp->next != NULL && temp->next->name < name) {
            temp = temp->next;
        }
        newProduct->next = temp->next;
        newProduct->prev = temp;
        if (temp->next != NULL) temp->next->prev = newProduct;
        else end = newProduct;
        temp->next = newProduct;
    }
    productCount++;
        // After inserting product
    updateIDs(); // <- this will fix the IDs after insertion

}

void updateIDs() {
    Product* temp = start;
    int newID = 1;
    while (temp != NULL) {
        temp->id = newID++;
        temp = temp->next;
    }
}


    void saveProducts() {
        ofstream file("product.txt");
        if (!file) {
            cout << "Error opening product file for writing.\n";
            return;
        }
        file << "Supermarket products\n";
        file << "ID\tName\tBrand\tCategory\tPrice\tQty\tUnit\tDate Added\n";
        file << "------------------------------------------------------------------------------------------------\n";
        Product* temp = start;
        while (temp != NULL) {
            file << temp->id << "\t"
                 << temp->name << "\t"
                 << temp->brand << "\t"
                 << temp->category << "\t"
                 << fixed << setprecision(2) << temp->price << "\t"
                 << temp->quantity << "\t"
                 << temp->unit << "\t"
                 << temp->dateTimeAdded << "\n";
            temp = temp->next;
        }
        file << "------------------------------------------------------------------------------------------------\n";
        file.close();
    }

public:
    SupermarketSystem() : start(NULL), end(NULL), productCount(0), nextID(1) {}

    ~SupermarketSystem() {
        Product* temp = start;
        while (temp != NULL) {
            Product* next = temp->next;
            delete temp;
            temp = next;
        }
    }

    void loadProducts() {
        ifstream file("product.txt");
        if (!file) {
            cout << "No product file found. Starting with empty inventory.\n";
            return;
        }
        string line;
        int maxID = 0;
        // Skip header lines
        for (int i = 0; i < 3; i++) getline(file, line);

        while (getline(file, line)) {
            if (line.find("------------------------------------------------------------------------------------------------") != string::npos) {
                break;
            }

            size_t pos = 0;
            string tokens[8];
            for (int i = 0; i < 8; i++) {
                size_t next_pos = line.find('\t', pos);
                if (next_pos == string::npos) next_pos = line.length();
                tokens[i] = line.substr(pos, next_pos - pos);
                pos = next_pos + 1;
            }

            try {
                int id = stoi(tokens[0]);
                string name = tokens[1];
                string brand = tokens[2];
                string category = tokens[3];
                double price = stod(tokens[4]);
                int quantity = stoi(tokens[5]);
                string unit = tokens[6];
                string dateTimeAdded = tokens[7];
                insertProduct(id, name, brand, category, price, quantity, unit, dateTimeAdded);
                if (id > maxID) maxID = id;
            } catch (...) {
                // Skip invalid lines
            }
        }
        nextID = maxID + 1;
        file.close();
    }

    void addProduct(string name, string brand, string category, double price, int quantity, string unit) {
        string dateTime = getCurrentDateTime();
        int id = nextID++;
        insertProduct(id, name, brand, category, price, quantity, unit, dateTime);
        saveProducts();
        cout << "Product added successfully with ID: " << id << "\n";
    }

    void displayProducts() {
        if (start == NULL) {
            cout << "No products in the system.\n";
            return;
        }
        cout << "\nSupermarket Inventory (Grouped by Category)\n";
        cout << "------------------------------------------------------------------------------------------------\n";
        cout << left
             << setw(5)  << "ID"
             << setw(20) << "Name"
             << setw(15) << "Brand"
             << setw(15) << "Category"
             << setw(10) << "Price"
             << setw(8)  << "Qty"
             << setw(10) << "Unit"
             << "Date Added\n";
        cout << "------------------------------------------------------------------------------------------------\n";

        Product* temp = start;
        while (temp != NULL) {
            cout << left
                 << setw(5)  << temp->id
                 << setw(20) << temp->name
                 << setw(15) << temp->brand
                 << setw(15) << temp->category
                 << setw(10) << fixed << setprecision(2) << temp->price
                 << setw(8)  << temp->quantity
                 << setw(10) << temp->unit
                 << temp->dateTimeAdded << "\n";
            temp = temp->next;
        }
        cout << "------------------------------------------------------------------------------------------------\n";
    }

    Product** searchByName(const string& name, int& count) {
        Product** results = new Product*[100]; // Max 100 results
        count = 0;
        Product* temp = start;
        while (temp != NULL && count < 100) {
            if (temp->name == name) {
                results[count++] = temp;
            }
            temp = temp->next;
        }
        return results;
    }

    void searchByName(const string& name) {
        int count;
        Product** products = searchByName(name, count);
        if (count == 0) {
            cout << "No products found with name: " << name << "\n";
            delete[] products;
            return;
        }
        if (count == 1) {
            displayProductDetails(products[0]);
            delete[] products;
            return;
        }
        cout << "\nMultiple products found with name: " << name << "\n";
        cout << "Please select which brand you're looking for:\n";
        for (int i = 0; i < count; i++) {
            cout << i + 1 << ". " << products[i]->brand << " (" << products[i]->category << ") - $"
                 << fixed << setprecision(2) << products[i]->price << "\n";
        }
        int choice;
        cout << "Enter your choice (1-" << count << "): ";
        while (!(cin >> choice) || choice < 1 || choice > count) {
            cout << "Invalid choice. Enter a number between 1 and " << count << ": ";
            cin.clear();
            while (cin.get() != '\n'); // Clear input buffer
        }
        displayProductDetails(products[choice - 1]);
        delete[] products;
    }

    void displayProductDetails(Product* product) {
        cout << "\nProduct Details:\n";
        cout << "----------------------------\n";
        cout << "ID: " << product->id << "\n";
        cout << "Name: " << product->name << "\n";
        cout << "Brand: " << product->brand << "\n";
        cout << "Category: " << product->category << "\n";
        cout << "Price: " << fixed << setprecision(2) << product->price <<" ETB"<< "\n";
        cout << "Quantity: " << product->quantity << " " << product->unit << "\n";
        cout << "Date Added: " << product->dateTimeAdded << "\n";
        cout << "----------------------------\n";
    }

    void updateQuantity(Product* product, int newQuantity) {
        if (product != NULL) {
            product->quantity = newQuantity;
            cout << "Quantity updated successfully!\n";
            saveProducts();
        } else {
            cout << "Product not found!\n";
        }
    }

    void deleteProduct(Product* product) {
        if (start == NULL || product == NULL) {
            cout << "Product not found!\n";
            return;
        }
        if (product->prev != NULL) {
            product->prev->next = product->next;
        } else {
            start = product->next;
        }
        if (product->next != NULL) {
            product->next->prev = product->prev;
        } else {
            end = product->prev;
        }
        delete product;
        productCount--;
        cout << "Product deleted successfully!\n";
        saveProducts();
    }

    void displayLowStock() {
        if (start == NULL) {
            cout << "No products in the system.\n";
            return;
        }
        cout << "\nLow Stock Products (Quantity < 5)\n";
        cout << "------------------------------------------------------------------------------------------------\n";
        cout << left
             << setw(5)  << "ID"
             << setw(20) << "Name"
             << setw(15) << "Brand"
             << setw(15) << "Category"
             << setw(10) << "Price"
             << setw(8)  << "Qty"
             << setw(10) << "Unit"
             << "Date Added\n";
        cout << "------------------------------------------------------------------------------------------------\n";
        Product* temp = start;
        bool found = false;
        while (temp != NULL) {
            if (temp->quantity < 5) {
                found = true;
                cout << left
                     << setw(5)  << temp->id
                     << setw(20) << temp->name
                     << setw(15) << temp->brand
                     << setw(15) << temp->category
                     << setw(10) << fixed << setprecision(2) << temp->price
                     << setw(8)  << temp->quantity
                     << setw(10) << temp->unit
                     << temp->dateTimeAdded << "\n";
            }
            temp = temp->next;
        }
        if (!found) {
            cout << "No low stock products found.\n";
        }
        cout << "------------------------------------------------------------------------------------------------\n";
    }
};

// Authentication function
bool authenticate(const string& username, const string& password, bool& isAdmin) {
    for (int i = 0; i < MAX_ACCOUNTS; i++) {
        if (accounts[i].username == username && accounts[i].password == password) {
            isAdmin = accounts[i].isAdmin;
            return true;
        }
    }
    return false;
}

// Menu functions
void displayAdminMenu() {
    cout << "\nSupermarket Management System - Admin\n";
    cout << "1. Add Product\n";
    cout << "2. Display All Products\n";
    cout << "3. Search Product by Name\n";
    cout << "4. Update Product Quantity\n";
    cout << "5. Delete Product\n";
    cout << "6. Display Low Stock Products\n";
    cout << "7. Logout\n";
    cout << "Enter your choice: ";
}

void adminMenu(SupermarketSystem& supermarket, const string& username) {
    int choice;
    while (true) {
        displayAdminMenu();
        while (!(cin >> choice) || choice < 1 || choice > 7) {
            cout << "Invalid choice. Please enter 1-7: ";
            cin.clear();
            while (cin.get() != '\n'); // Clear input buffer
        }
        cin.ignore();
        switch (choice) {
        case 1: {
            string name, brand, category, unit;
            double price;
            int quantity;
            cout << "Enter product name: ";
            getline(cin, name);
            cout << "Enter brand: ";
            getline(cin, brand);
            cout << "Enter category: ";
            getline(cin, category);
            cout << "Enter price: ";
            while (!(cin >> price) || price <= 0) {
                cout << "Invalid price. Enter a positive number: ";
                cin.clear();
                while (cin.get() != '\n'); // Clear input buffer
            }
            cout << "Enter quantity: ";
            while (!(cin >> quantity) || quantity < 0) {
                cout << "Invalid quantity. Enter a non-negative integer: ";
                cin.clear();
                while (cin.get() != '\n'); // Clear input buffer
            }
            cin.ignore();
            cout << "Enter unit (e.g., kg, pcs): ";
            getline(cin, unit);
            supermarket.addProduct(name, brand, category, price, quantity, unit);
            break;
        }
        case 2:
            supermarket.displayProducts();
            break;
        case 3: {
            cout << "Enter product name to search: ";
            string name;
            getline(cin, name);
            supermarket.searchByName(name);
            break;
        }
        case 4: {
            cout << "Enter product name to update quantity: ";
            string name;
            getline(cin, name);
            int count;
            Product** products = supermarket.searchByName(name, count);
            if (count == 0) {
                cout << "Product not found.\n";
                delete[] products;
                break;
            }
            int productChoice;
            if (count > 1) {
                cout << "Multiple products found:\n";
                for (int i = 0; i < count; i++) {
                    cout << i + 1 << ". " << products[i]->brand << " (" << products[i]->category << ")\n";
                }
                cout << "Enter which product to update (1-" << count << "): ";
                while (!(cin >> productChoice) || productChoice < 1 || productChoice > count) {
                    cout << "Invalid choice. Enter 1-" << count << ": ";
                    cin.clear();
                    while (cin.get() != '\n'); // Clear input buffer
                }
            } else {
                productChoice = 1;
            }
            int quantity;
            cout << "Enter new quantity: ";
            while (!(cin >> quantity) || quantity < 0) {
                cout << "Invalid quantity. Enter a non-negative integer: ";
                cin.clear();
                while (cin.get() != '\n'); // Clear input buffer
            }
            supermarket.updateQuantity(products[productChoice - 1], quantity);
            cin.ignore();
            delete[] products;
            break;
        }
        case 5: {
            cout << "Enter product name to delete: ";
            string name;
            getline(cin, name);
            int count;
            Product** products = supermarket.searchByName(name, count);
            if (count == 0) {
                cout << "Product not found.\n";
                delete[] products;
                break;
            }
            int productChoice;
            if (count > 1) {
                cout << "Multiple products found:\n";
                for (int i = 0; i < count; i++) {
                    cout << i + 1 << ". " << products[i]->brand << " (" << products[i]->category << ")\n";
                }
                cout << "Enter which product to delete (1-" << count << "): ";
                while (!(cin >> productChoice) || productChoice < 1 || productChoice > count) {
                    cout << "Invalid choice. Enter 1-" << count << ": ";
                    cin.clear();
                    while (cin.get() != '\n'); // Clear input buffer
                }
            } else {
                productChoice = 1;
            }
            supermarket.deleteProduct(products[productChoice - 1]);
            delete[] products;
            break;
        }
        case 6:
            supermarket.displayLowStock();
            break;
        case 7:
            cout << "Logging out...\n";
            return;
        }
    }
}

int main() {
    SupermarketSystem supermarket;
    supermarket.loadProducts();

    while (true) {
        cout << "\nWelcome to Supermarket System\n";
        cout << "1. Admin Login\n";
        cout << "2. Exit\n";
        cout << "Enter your choice: ";
        int mainChoice;
        while (!(cin >> mainChoice) || mainChoice < 1 || mainChoice > 2) {
            cout << "Invalid choice. Please enter 1-2: ";
            cin.clear();
            while (cin.get() != '\n'); // Clear input buffer
        }
        cin.ignore();

        if (mainChoice == 1) {
            string username, password;
            bool isAdmin;
            cout << "Admin Login\nUsername: ";
            getline(cin, username);
            cout << "Password: ";
            getline(cin, password);
            if (authenticate(username, password, isAdmin)) {
                if (isAdmin) {
                    cout << "Login successful!\n";
                    adminMenu(supermarket, username);
                } else {
                    cout << "This is not an admin account.\n";
                }
            } else {
                cout << "Invalid username or password.\n";
            }
        } else if (mainChoice == 2) {
            cout << "Exiting system. Goodbye!\n";
            break;
        }
    }
    return 0;
}
