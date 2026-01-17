#include <iostream>
#include <string>
#include <iomanip>
#include <cstdlib>
using namespace std;

#define MAX_PRODUCTS 1000
#define MAX_CATEGORIES 100
#define MAX_SUPPLIERS 100
#define MAX_TRANSACTIONS 1000

struct Product {
       string name; 
       int id; 
       int quantity;
       double price;
       string category; 
       int minStock; };

struct Category { 
    string name; 
    string description;};

struct Supplier { 
    string name;
    string contactInfo;};

struct Transaction { 
    int productId; 
    string productName;
    int quantity;
    double price; 
    double total;
    string type; };

// Utility Functions
void clearTerminal();
void showMessage(string msg);
void displayMenu();
int findProductById(Product *products, int count, int id);
int findProductByName(Product *products, int count, string name);
int findCategoryByName(Category *categories, int count, string name);
int findSupplierByName(Supplier *suppliers, int count, string name);
bool checkDuplicateId(Product *products, int count, int id);
bool isValidValue(int qty, double price, int min);

// Product Functions
bool addProduct(Product *products, int *count, string name, int id, int qty, double price, string cat, int min);
void updateProduct(Product *products, int count, int id, string name, int qty, double price, string cat, int min);
void removeProduct(Product *products, int *count, int id);
bool buyProduct(Product *products, int count, string name, int qty);
void displayAllProductsTable(Product *products, int count);
void checkStockAlerts(Product *products, int count);

// Category Functions
void addCategory(Category *categories, int *count, string name, string desc);
void updateCategory(Category *categories, int count, string name, string desc);
void removeCategory(Category *categories, int *count, string name);
void displayAllCategories(Category *categories, int count);

// Supplier Functions
void addSupplier(Supplier *suppliers, int *count, string name, string contact);
void updateSupplier(Supplier *suppliers, int count, string name, string contact);
void removeSupplier(Supplier *suppliers, int *count, string name);
void displayAllSuppliers(Supplier *suppliers, int count);

// Transaction Functions
void addTransaction(Transaction *transactions, int *count, int pid, string pname, int qty, double price, string type);
void displayTransactionHistory(Transaction *transactions, int count);
void initializeSampleData(Product *products, int *pc, Category *categories, int *cc, Supplier *suppliers, int *sc);

void clearTerminal() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void showMessage(string msg) {
    clearTerminal();
    cout << "\n====================================================\n";
    cout << "| " << left << setw(52) << msg << " |\n";
    cout << "====================================================\n\n";
}

void displayMenu() {
    clearTerminal();
    cout << "\n====================================================\n";
    cout << "|            Inventory Management System           |\n";
    cout << "====================================================\n";
    cout << "|  --Product Options--                             |\n";
    cout << "|  1. Add Product      4. Stock Alerts             |\n";
    cout << "|  2. Update Product   5. Display All Products     |\n";
    cout << "|  3. Remove Product   6. Buy Product              |\n";
    cout << "====================================================\n";
    cout << "|  --Category Options--                            |\n";
    cout << "|  7. Add Category     9. Display All Categories   |\n";
    cout << "|  8. Update Category  10. Remove Category         |\n";
    cout << "====================================================\n";
    cout << "|  --Supplier Options--                            |\n";
    cout << "|  11. Add Supplier    13. Display All Suppliers   |\n";
    cout << "|  12. Update Supplier 14. Remove Supplier         |\n";
    cout << "====================================================\n";
    cout << "|  15. Transaction History                         |\n";
    cout << "|  0. Exit                                         |\n";
    cout << "====================================================\n";
}

int findProductById(Product *products, int count, int id) {
    for (int i = 0; i < count; ++i) {
        if (products[i].id == id) {
            return i;
        }
    }
    return -1;
}

int findProductByName(Product *products, int count, string name) {
    for (int i = 0; i < count; ++i) {
        if (products[i].name == name) {
            return i;
        }
    }
    return -1;
}

int findCategoryByName(Category *categories, int count, string name) {
    for (int i = 0; i < count; ++i) {
        if (categories[i].name == name) {
            return i;
        }
    }
    return -1;
}

int findSupplierByName(Supplier *suppliers, int count, string name) {
    for (int i = 0; i < count; ++i) {
        if (suppliers[i].name == name) {
            return i;
        }
    }
    return -1;
}

bool checkDuplicateId(Product *products, int count, int id) {
    for (int i = 0; i < count; ++i) {
        if (products[i].id == id) {
            return true;
        }
    }
    return false;
}

bool isValidValue(int qty, double price, int min) {
    return qty >= 0 && price >= 0 && min >= 0;
}

void displayAllProductsTable(Product *products, int count) {
    clearTerminal();
    if (count == 0) {
        showMessage("No products in inventory!");
        return;
    }
    cout << "\n====================================================\n";
    cout << "|                ALL PRODUCTS                      |\n";
    cout << "====================================================\n";
    cout << "| ID  | Name       | Category   | Qty | Min | Price |\n";
    cout << "====================================================\n";
    for (int i = 0; i < count; ++i) {
        cout << "| " << setw(3) << products[i].id << " | " << setw(10) << left 
             << products[i].name.substr(0, 10) << " | " << setw(10) << left 
             << products[i].category.substr(0, 10) << " | " << setw(3) << products[i].quantity
             << " | " << setw(3) << products[i].minStock << " | $" << setw(6) 
             << fixed << setprecision(2) << products[i].price << " |\n";
    }
    cout << "====================================================\n\n";
}

bool addProduct(Product *products, int *count, string name, int id, int qty, double price, string cat, int min) {
    if (*count >= MAX_PRODUCTS) {
        showMessage("Maximum products limit reached!");
        return false;
    }
    if (checkDuplicateId(products, *count, id)) {
        showMessage("Product ID already exists!");
        return false;
    }
    if (!isValidValue(qty, price, min)) {
        showMessage("Invalid input values!");
        return false;
    }
    products[*count].name = name;
    products[*count].id = id;
    products[*count].quantity = qty;
    products[*count].price = price;
    products[*count].category = cat;
    products[*count].minStock = min;
    (*count)++;
    showMessage("Product Added Successfully");
    return true;
}

void updateProduct(Product *products, int count, int id, string name, int qty, double price, string cat, int min) {
    int index = findProductById(products, count, id);
    if (index == -1) {
        showMessage("Product Not Found!");
        return;
    }
    if (!isValidValue(qty, price, min)) {
        showMessage("Invalid input values!");
        return;
    }
    products[index].name = name;
    products[index].quantity = qty;
    products[index].price = price;
    products[index].category = cat;
    products[index].minStock = min;
    showMessage("Product Updated Successfully");
}

void removeProduct(Product *products, int *count, int id) {
    int index = findProductById(products, *count, id);
    if (index == -1) {
        showMessage("Product Not Found!");
        return;
    }
    for (int i = index; i < (*count) - 1; ++i) {
        products[i] = products[i + 1];
    }
    (*count)--;
    showMessage("Product Removed Successfully");
}

bool buyProduct(Product *products, int count, string name, int qty) {
    if (qty <= 0) {
        showMessage("Invalid quantity entered!");
        return false;
    }
    int index = findProductByName(products, count, name);
    if (index == -1) {
        showMessage("Product Not Found!");
        return false;
    }
    if (products[index].quantity < qty) {
        clearTerminal();
        cout << "\n====================================================\n";
        cout << "|        Insufficient quantity available!          |\n";
        cout << "|        Product: " << setw(35) << left << products[index].name << " |\n";
        cout << "|        Available: " << setw(33) << products[index].quantity << " |\n";
        cout << "|        Requested: " << setw(33) << qty << " |\n";
        cout << "====================================================\n\n";
        return false;
    }
    double unitPrice = products[index].price;
    double totalAmount = unitPrice * qty;
    products[index].quantity -= qty;
    
    clearTerminal();
    cout << "\n====================================================\n";
    cout << "|                  PURCHASE INVOICE                 |\n";
    cout << "====================================================\n";
    cout << "| Product Name: " << setw(36) << left << products[index].name << " |\n";
    cout << "| Product ID: " << setw(38) << products[index].id << " |\n";
    cout << "| Category: " << setw(40) << products[index].category << " |\n";
    cout << "| Quantity Purchased: " << setw(31) << qty << " |\n";
    cout << "| Unit Price: $" << setw(38) << fixed << setprecision(2) << unitPrice << " |\n";
    cout << "| ------------------------------------------------ |\n";
    cout << "| Total Amount: $" << setw(36) << fixed << setprecision(2) << totalAmount << " |\n";
    cout << "| Remaining Stock: " << setw(32) << products[index].quantity << " |\n";
    cout << "====================================================\n";
    if (products[index].quantity <= products[index].minStock) {
        cout << "| WARNING: Stock is at or below minimum level!  |\n";
        cout << "| Minimum Required: " << setw(31) << products[index].minStock << " |\n";
        cout << "====================================================\n\n";
    } else {
        cout << "====================================================\n\n";
    }
    return true;
}


void checkStockAlerts(Product *products, int count) {
    bool hasAlerts = false;
    for (int i = 0; i < count; ++i) {
        if (products[i].quantity <= products[i].minStock) {
            if (!hasAlerts) {
                cout << "\n====================================================\n";
                cout << "|              STOCK ALERT WARNING                |\n";
                cout << "====================================================\n";
                hasAlerts = true;
            }
            cout << "| " << setw(15) << products[i].name.substr(0, 15) << " | Stock: " 
                 << setw(4) << products[i].quantity << " | Min: " << setw(4) << products[i].minStock << " |\n";
        }
    }
    if (hasAlerts) {
        cout << "====================================================\n\n";
    }
}

void addCategory(Category *categories, int *count, string name, string desc) {
    if (*count >= MAX_CATEGORIES) {
        showMessage("Maximum categories limit reached!");
        return;
    }
    if (findCategoryByName(categories, *count, name) != -1) {
        showMessage("Category already exists!");
        return;
    }
    categories[*count].name = name;
    categories[*count].description = desc;
    (*count)++;
    showMessage("Category Added Successfully");
}

void updateCategory(Category *categories, int count, string name, string desc) {
    int index = findCategoryByName(categories, count, name);
    if (index == -1) {
        showMessage("Category Not Found!");
        return;
    }
    categories[index].description = desc;
    showMessage("Category Updated Successfully");
}

void removeCategory(Category *categories, int *count, string name) {
    int index = findCategoryByName(categories, *count, name);
    if (index == -1) {
        showMessage("Category Not Found!");
        return;
    }
    for (int i = index; i < (*count) - 1; ++i) {
        categories[i] = categories[i + 1];
    }
    (*count)--;
    showMessage("Category Removed Successfully");
}

void displayAllCategories(Category *categories, int count) {
    clearTerminal();
    if (count == 0) {
        showMessage("No categories found!");
        return;
    }
    cout << "\n====================================================\n";
    cout << "|                ALL CATEGORIES                    |\n";
    cout << "====================================================\n";
    cout << "| Name       | Description                         |\n";
    cout << "====================================================\n";
    for (int i = 0; i < count; ++i) {
        cout << "| " << setw(10) << left << categories[i].name.substr(0, 10) << " | " 
             << setw(37) << left << categories[i].description.substr(0, 37) << " |\n";
    }
    cout << "====================================================\n\n";
}

void addSupplier(Supplier *suppliers, int *count, string name, string contact) {
    if (*count >= MAX_SUPPLIERS) {
        showMessage("Maximum suppliers limit reached!");
        return;
    }
    if (findSupplierByName(suppliers, *count, name) != -1) {
        showMessage("Supplier already exists!");
        return;
    }
    suppliers[*count].name = name;
    suppliers[*count].contactInfo = contact;
    (*count)++;
    showMessage("Supplier Added Successfully");
}

void updateSupplier(Supplier *suppliers, int count, string name, string contact) {
    int index = findSupplierByName(suppliers, count, name);
    if (index == -1) {
        showMessage("Supplier Not Found!");
        return;
    }
    suppliers[index].contactInfo = contact;
    showMessage("Supplier Updated Successfully");
}

void removeSupplier(Supplier *suppliers, int *count, string name) {
    int index = findSupplierByName(suppliers, *count, name);
    if (index == -1) {
        showMessage("Supplier Not Found!");
        return;
    }
    for (int i = index; i < (*count) - 1; ++i) {
        suppliers[i] = suppliers[i + 1];
    }
    (*count)--;
    showMessage("Supplier Removed Successfully");
}

void displayAllSuppliers(Supplier *suppliers, int count) {
    clearTerminal();
    if (count == 0) {
        showMessage("No suppliers found!");
        return;
    }
    cout << "\n====================================================\n";
    cout << "|                ALL SUPPLIERS                     |\n";
    cout << "====================================================\n";
    cout << "| Name       | Contact Info                        |\n";
    cout << "====================================================\n";
    for (int i = 0; i < count; ++i) {
        cout << "| " << setw(10) << left << suppliers[i].name.substr(0, 10) << " | " 
             << setw(37) << left << suppliers[i].contactInfo.substr(0, 37) << " |\n";
    }
    cout << "====================================================\n\n";
}

void addTransaction(Transaction *transactions, int *count, int pid, string pname, int qty, double price, string type) {
    if (*count >= MAX_TRANSACTIONS) {
        return;
    }
    transactions[*count].productId = pid;
    transactions[*count].productName = pname;
    transactions[*count].quantity = qty;
    transactions[*count].price = price;
    transactions[*count].total = price * qty;
    transactions[*count].type = type;
    (*count)++;
}

void displayTransactionHistory(Transaction *transactions, int count) {
    clearTerminal();
    if (count == 0) {
        showMessage("No transactions found!");
        return;
    }
    
    double totalSales = 0;
    double totalAdds = 0;
    cout << "\n====================================================\n";
    cout << "|              TRANSACTION HISTORY                 |\n";
    cout << "====================================================\n";
    cout << "| #   | ID  | Product Name    | Qty | Unit $  | Total $   | Type |\n";
    cout << "====================================================\n";
    for (int i = 0; i < count; ++i) {
        if (transactions[i].type == "SALE") {
            totalSales += transactions[i].total;
        } else if (transactions[i].type == "ADD") {
            totalAdds += transactions[i].total;
        }
        cout << "| " << setw(3) << (i + 1) << " | " << setw(3) << transactions[i].productId 
             << " | " << setw(15) << left << transactions[i].productName.substr(0, 15)
             << " | " << setw(3) << transactions[i].quantity
             << " | $" << setw(7) << fixed << setprecision(2) << transactions[i].price
             << " | $" << setw(8) << fixed << setprecision(2) << transactions[i].total
             << " | " << setw(4) << transactions[i].type << " |\n";
    }
    cout << "====================================================\n";
    cout << "| Summary:                                          |\n";
    cout << "| Total ADD Transactions: $" << setw(31) << fixed << setprecision(2) << totalAdds << " |\n";
    cout << "| Total SALE Transactions: $" << setw(30) << fixed << setprecision(2) << totalSales << " |\n";
    cout << "| Net Value: $" << setw(38) << fixed << setprecision(2) << (totalAdds - totalSales) << " |\n";
    cout << "====================================================\n\n";
}

void initializeSampleData(Product *products, int *pc, Category *categories, int *cc, Supplier *suppliers, int *sc) {
    addCategory(categories, cc, "Children", "This Category is for Children");
    addCategory(categories, cc, "Electronics", "This Category is for Electronics");
    addProduct(products, pc, "Bags", 1, 10, 19.99, "Children", 5);
    addProduct(products, pc, "Toys", 2, 10, 19.99, "Children", 5);
    addProduct(products, pc, "Laptop", 3, 15, 29.99, "Electronics", 5);
    addProduct(products, pc, "Charger", 4, 15, 29.99, "Electronics", 5);
    addSupplier(suppliers, sc, "Supplier1", "ContactInfo1");
    addSupplier(suppliers, sc, "Supplier2", "ContactInfo2");
}

int main() {
    Product products[MAX_PRODUCTS];
    Category categories[MAX_CATEGORIES];
    Supplier suppliers[MAX_SUPPLIERS];
    Transaction transactions[MAX_TRANSACTIONS];
    int productCount = 0, categoryCount = 0, supplierCount = 0, transactionCount = 0;
    initializeSampleData(products, &productCount, categories, &categoryCount, suppliers, &supplierCount);

    int choice;
    do {
        displayMenu();
        checkStockAlerts(products, productCount);
        cout << "\nEnter your choice: ";
        cin >> choice;
        cout << endl;

        switch (choice) {
            case 1: {
                string name, category;
                int id, quantity, minStock;
                double price;
                cout << "\n--- Add New Product ---\n";
                cout << "Enter product name: ";
                cin.ignore();
                getline(cin, name);
                cout << "Enter product ID: ";
                cin >> id;
                cout << "Enter category name: ";
                cin.ignore();
                getline(cin, category);
                cout << "Enter product quantity: ";
                cin >> quantity;
                cout << "Enter minimum stock level: ";
                cin >> minStock;
                cout << "Enter product price: $";
                cin >> price;
                if (addProduct(products, &productCount, name, id, quantity, price, category, minStock)) {
                    addTransaction(transactions, &transactionCount, id, name, quantity, price, "ADD");
                }
                break;
            }
            case 2: {
                int id, quantity, minStock;
                string name, category;
                double price;
                cout << "\n--- Update Product ---\n";
                cout << "Enter product ID to update: ";
                cin >> id;
                cout << "Enter new product name: ";
                cin.ignore();
                getline(cin, name);
                cout << "Enter new category name: ";
                getline(cin, category);
                cout << "Enter new product quantity: ";
                cin >> quantity;
                cout << "Enter new minimum stock level: ";
                cin >> minStock;
                cout << "Enter new product price: $";
                cin >> price;
                updateProduct(products, productCount, id, name, quantity, price, category, minStock);
                break;
            }
            case 3: {
                int id;
                cout << "\n--- Remove Product ---\n";
                cout << "Enter product ID to remove: ";
                cin >> id;
                removeProduct(products, &productCount, id);
                break;
            }
            case 4: {
                clearTerminal();
                checkStockAlerts(products, productCount);
                bool hasAlerts = false;
                for (int i = 0; i < productCount; ++i) {
                    if (products[i].quantity <= products[i].minStock) {
                        hasAlerts = true;
                        break;
                    }
                }
                if (!hasAlerts) {
                    cout << "\n====================================================\n";
                    cout << "|            No stock alerts at this time!          |\n";
                    cout << "====================================================\n\n";
                }
                break;
            }
            case 5: {
                displayAllProductsTable(products, productCount);
                break;
            }
            case 6: {
                string name;
                int quantity;
                cout << "\n--- Buy Product ---\n";
                cout << "Enter product name to buy: ";
                cin.ignore();
                getline(cin, name);
                cout << "Enter quantity to buy: ";
                cin >> quantity;
                int index = findProductByName(products, productCount, name);
                if (index != -1) {
                    if (buyProduct(products, productCount, name, quantity)) {
                        addTransaction(transactions, &transactionCount, products[index].id, name, quantity, products[index].price, "SALE");
                    }
                } else {
                    showMessage("Product Not Found!");
                }
                break;
            }
            case 7: {
                string name, description;
                cout << "\n--- Add Category ---\n";
                cout << "Enter category name: ";
                cin.ignore();
                getline(cin, name);
                cout << "Enter category description: ";
                getline(cin, description);
                addCategory(categories, &categoryCount, name, description);
                break;
            }
            case 8: {
                string name, description;
                cout << "\n--- Update Category ---\n";
                cout << "Enter category name to update: ";
                cin.ignore();
                getline(cin, name);
                cout << "Enter new category description: ";
                getline(cin, description);
                updateCategory(categories, categoryCount, name, description);
                break;
            }
            case 9: {
                displayAllCategories(categories, categoryCount);
                break;
            }
            case 10: {
                string name;
                cout << "\n--- Remove Category ---\n";
                cout << "Enter category name to remove: ";
                cin.ignore();
                getline(cin, name);
                removeCategory(categories, &categoryCount, name);
                break;
            }
            case 11: {
                string name, contactInfo;
                cout << "\n--- Add Supplier ---\n";
                cout << "Enter supplier name: ";
                cin.ignore();
                getline(cin, name);
                cout << "Enter supplier contact info: ";
                getline(cin, contactInfo);
                addSupplier(suppliers, &supplierCount, name, contactInfo);
                break;
            }
            case 12: {
                string name, contactInfo;
                cout << "\n--- Update Supplier ---\n";
                cout << "Enter supplier name to update: ";
                cin.ignore();
                getline(cin, name);
                cout << "Enter new supplier contact info: ";
                getline(cin, contactInfo);
                updateSupplier(suppliers, supplierCount, name, contactInfo);
                break;
            }
            case 13: {
                displayAllSuppliers(suppliers, supplierCount);
                break;
            }
            case 14: {
                string name;
                cout << "\n--- Remove Supplier ---\n";
                cout << "Enter supplier name to remove: ";
                cin.ignore();
                getline(cin, name);
                removeSupplier(suppliers, &supplierCount, name);
                break;
            }
            case 15: {
                displayTransactionHistory(transactions, transactionCount);
                break;
            }
            case 0: {
                showMessage("Thank you for using Inventory Management System!");
                break;
            }
            default: {
                showMessage("Invalid choice! Please try again.");
                break;
            }
        }
        if (choice != 0) {
            cout << "\nPress Enter to continue...";
            cin.ignore();
            cin.get();
        }
    } while (choice != 0);
    return 0;
}
