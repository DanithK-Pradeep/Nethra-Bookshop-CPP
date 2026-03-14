#include <iostream>
#include <fstream>
#include <vector>
#include <cstdlib>
#include <iomanip> // For setw function
#include <algorithm> // For std::find
#include <iomanip>
#include <unordered_set>



using namespace std;
struct OrderItem {
    int bookId;
    string title;
    double price;
    int quantity;
};

struct Order {
    int orderId;
    string customerUsername;
    vector<OrderItem> orderItems;
    double totalBill;
};

class Book {
public:
    int id;
    string title;
    string author;
    double price;
    string edition;
    int public_year;
    int qty;

    Book(int id, string title, string author, double price, string edition, int public_year, int qty)
        : id(id), title(title), author(author), price(price), edition(edition), public_year(public_year), qty(qty) {}

    void saveToFile(ofstream& outFile) const {
        outFile << id << "\t" << title << "\t" << author << "\t" << price << "\t" << edition << "\t" << public_year << "\t" << qty << endl;
    }
};

class Customer {
public:
    string username;
    string password;
    string name;
    string address;
    string mobile;

    Customer(string username, string password, string name, string address, string mobile)
        : username(username), password(password), name(name), address(address), mobile(mobile) {}
};

class Bookshop {
public:
    void displayInfo() {

        cout << "                                                        THE NETHRA BOOK SHOP                                                   " << endl;
        cout << "                                               Address: 123 Main Street,Kurunegala Road,Kandy                                  " << endl;
        cout << "                                               Mobile: 0111 123 456                                                            " << endl;
        cout << "                                                                                                                               " << endl; 
        cout << "                                                                                                                               " << endl;
        cout << "                                                                                                                               " << endl;
       
    }
};

class Admin {
private:
    int lastBookId;

public:
    Admin() : lastBookId(0) {}

    bool login(string username, string password) {
        return (username == "admin" && password == "admin");
    }

    void addBook(vector<Book>& books) {
        int id = ++lastBookId;
        string title, author, edition;
        double price;
        int public_year;
        int qty;

        cout << "Enter Book Title: ";
        cin.ignore();
        getline(cin, title);

        cout << "Enter Book Author: ";
        getline(cin, author);

        cout << "Enter Book Edition: ";
        getline(cin, edition);

        cout << "Enter Book Price: ";
        cin >> price;

        cout << "Enter Public Year: ";
        cin >> public_year;

        cout << "Enter Qty: ";
        cin >> qty;

        books.push_back(Book(id, title, author, price, edition, public_year, qty));

        saveBooksToFile(books);

        cout << "Book added successfully!" << endl;
    }

    void saveBooksToFile(const vector<Book>& books) {
        ofstream outFile("books.txt");
        if (outFile.is_open()) {
            for (const auto& book : books) {
                book.saveToFile(outFile);
            }
            outFile.close();
        } else {
            cerr << "Unable to open the file 'books.txt' for writing." << endl;
        }
    }

    void showBooks(const vector<Book>& books) {
        if (books.empty()) {
            cout << "No books available." << endl;
        } else {
            cout << "-----------------------------------------------------------------------------------------------" << endl;
            cout << "| ID   | Title                         | Author                        | Price    | Edition | Year | Qty |" << endl;
            cout << "-----------------------------------------------------------------------------------------------" << endl;

            for (const auto& book : books) {
                cout << "| " << setw(4) << book.id << " | " << setw(30) << book.title << " | " << setw(30) << book.author
                     << " | $" << setw(8) << fixed << setprecision(2) << book.price << " | " << setw(7) << book.edition
                     << " | " << setw(4) << book.public_year << " | " << setw(3) << book.qty << " |" << endl;
            }

            cout << "-----------------------------------------------------------------------------------------------" << endl;
        }
    }

    void showCustomerDetails(const vector<Customer>& customers) {
        if (customers.empty()) {
            cout << "No customers available." << endl;
        } else {
            cout << setw(15) << left << "Username" << setw(15) << left << "Password"
                 << setw(15) << left << "Name" << setw(30) << left << "Address" << setw(15) << left << "Mobile" << endl;
            cout << string(90, '-') << endl;

            for (const auto& customer : customers) {
                cout << setw(15) << left << customer.username << setw(15) << left << customer.password
                     << setw(15) << left << customer.name << setw(30) << left << customer.address
                     << setw(15) << left << customer.mobile << endl;
            }
        }
    }

   

    void logout() {
        cout << "Admin logged out successfully!" << endl;
    }
    void showCustomerOrders() {
        ifstream ordersFile("orders.txt");
        if (!ordersFile.is_open()) {
            cout << "Unable to open orders file." << endl;
            return;
        }

        cout << "Customer Orders:" << endl;
        cout << "---------------------------------------------------------------------" << endl;
        cout << "| Order ID | Customer          | Book Name          | Quantity | Discount | Subtotal |" << endl;
        cout << "---------------------------------------------------------------------" << endl;

        while (true) {
            string orderId, customer, bookName, quantity, discount, subtotal;

            getline(ordersFile, orderId, '\t');
            if (ordersFile.eof()) {
                break;  // Break loop if end of file is reached
            }

            getline(ordersFile, customer, '\t');
            getline(ordersFile, bookName, '\t');
            getline(ordersFile, quantity, '\t');
            getline(ordersFile, discount, '\t');
            getline(ordersFile, subtotal);

            cout << "| " << setw(9) << orderId << " | " << setw(16) << customer << " | "
                 << setw(18) << bookName << " | " << setw(8) << quantity << " | "
                 << setw(9) << discount << " | " << setw(9) << subtotal << " |" << endl;
        }

        cout << "---------------------------------------------------------------------" << endl;

        ordersFile.close();
    }
};

class CustomerManager {
private:
    vector<Customer> customers;
    int lastOrderId;

public:
	CustomerManager() : lastOrderId(0) {}
    bool isCustomerRegistered(string username) {
        auto it = find_if(customers.begin(), customers.end(),
                          [username](const Customer& customer) { return customer.username == username; });

        return it != customers.end();
    }

    void signUp() {
        string username, password, name, address, mobile;

        cout << "Enter Username: ";
        cin >> username;

        cout << "Enter Password: ";
        cin >> password;

        cout << "Enter Name: ";
        cin.ignore();
        getline(cin, name);

        cout << "Enter Address: ";
        getline(cin, address);

        cout << "Enter Mobile: ";
        cin >> mobile;

        customers.push_back(Customer(username, password, name, address, mobile));

        saveCustomersToFile(customers);

        cout << "Registration successful!" << endl;
    }

    bool signIn(string& username, string& password) {
        cout << "Are you already registered? (Y/N): ";
        char registeredChoice;
        cin >> registeredChoice;

        if (toupper(registeredChoice) == 'N') {
            signUp();
            return true;
        } else if (toupper(registeredChoice) == 'Y') {
            cout << "Enter Username: ";
            cin >> username;

            cout << "Enter Password: ";
            cin >> password;

            auto it = find_if(customers.begin(), customers.end(),
                              [username, password](const Customer& customer) {
                                  return customer.username == username && customer.password == password;
                              });

            if (it != customers.end()) {
                cout << "Customer login successful!" << endl;
                return true;
            } else {
                cout << "Invalid credentials. Customer login failed." << endl;
            }
        } else {
            cout << "Invalid choice. Exiting Customer Login." << endl;
        }

        return false;
    }



	void viewBooks(const vector<Book>& books) {
        // Function to view available books
        if (books.empty()) {
            cout << "No books available." << endl;
        } else {
            cout << setw(5) << left << "ID" << setw(25) << left << "Title"
                 << setw(20) << left << "Author" << setw(10) << left << "Price"
                 << setw(15) << left << "Edition" << setw(15) << left << "Public Year"
                 << setw(5) << left << "Qty" << endl;
            cout << string(105, '-') << endl;

            for (const auto& book : books) {
                cout << setw(5) << left << book.id << setw(25) << left << book.title
                     << setw(20) << left << book.author << setw(10) << left << book.price
                     << setw(15) << left << book.edition << setw(15) << left << book.public_year
                     << setw(5) << left << book.qty << endl;
            }
        }
    }

	void placeOrder(vector<Book>& books) {
    // Function to place an order

    int orderId = ++lastOrderId;
    string customerUsername;
    vector<OrderItem> orderItems;

    cout << "Enter your username: ";
    cin >> customerUsername;

    // Display available books
    cout << "\nAvailable Books:\n";
    viewBooks(books);

    // Order multiple books
    char orderChoice;
    do {
        string bookName;
        int quantity;
        cout << "\nEnter Book Name to add to your order: ";
        cin >> bookName;

        auto it = find_if(books.begin(), books.end(), [bookName](const Book& book) {
            return book.title == bookName;
        });

        if (it != books.end() && it->qty > 0) {
            cout << "Enter quantity: ";
            cin >> quantity;

            if (quantity > 0 && quantity <= it->qty) {
                orderItems.push_back({it->id, it->title, it->price, quantity});
                it->qty -= quantity;
            } else {
                cout << "Invalid quantity. Please try again." << endl;
            }
        } else {
            cout << "Invalid Book Name or insufficient quantity. Please try again." << endl;
        }

        cout << "Do you want to add another book to your order? (Y/N): ";
        cin >> orderChoice;

    } while (toupper(orderChoice) == 'Y');

    // Calculate total bill and apply discount if applicable
    double totalBill = calculateTotalBill(orderItems);

    // Display order details
    cout << "\nOrder Details:\n";
    displayOrderDetails(orderId, customerUsername, orderItems, totalBill, books);

    // Store order details in orders.txt
    saveOrderToFile({orderId, customerUsername, orderItems, totalBill}, books);
}

double calculateTotalBill(const vector<OrderItem>& orderItems) {
    double totalBill = 0.0;

    for (const auto& item : orderItems) {
        // Check if quantity is greater than 5, and apply a 5% discount
        double itemTotal = (item.quantity > 5) ? (item.price * item.quantity * 0.95) : (item.price * item.quantity);
        totalBill += itemTotal;
    }

    return totalBill;
}


void displayOrderDetails(int orderId, const string& customerUsername, const vector<OrderItem>& orderItems, double totalBill, const vector<Book>& books) {
    cout << "Order ID: " << orderId << endl;
    cout << "Customer: " << customerUsername << endl;

    cout << setw(25) << left << "Title"
         << setw(10) << left << "Price" << setw(10) << left << "Quantity"
         << setw(15) << left << "Discount" << setw(15) << left << "Subtotal" << endl;
    cout << string(75, '-') << endl;

    for (const auto& item : orderItems) {
        auto bookIt = find_if(books.begin(), books.end(), [item](const Book& book) {
            return book.id == item.bookId;
        });

        if (bookIt != books.end()) {
            double itemTotal = item.price * item.quantity;
            double discount = 0.0;

            
            if (item.quantity > 5) {
                discount = itemTotal * 0.05;
                itemTotal -= discount;
            }

            cout << setw(25) << left << bookIt->title
                 << setw(10) << left << item.price << setw(10) << left << item.quantity
                 << setw(15) << left << discount << setw(15) << left << itemTotal << endl;
        }
    }

    cout << "Total Bill: $" << totalBill << endl;
}

void saveOrderToFile(const Order& order, const vector<Book>& books) {
    ofstream outFile("orders.txt", ios::app);
    if (outFile.is_open()) {
        outFile << order.orderId << "\t" << order.customerUsername << "\t";

        for (const auto& item : order.orderItems) {
            auto bookIt = find_if(books.begin(), books.end(), [item](const Book& book) {
                return book.id == item.bookId;
            });

            if (bookIt != books.end()) {
                double itemTotal = item.price * item.quantity;
                double discount = 0.0;

                // Check if quantity is greater than 5, and apply a 5% discount
                if (item.quantity > 5) {
                    discount = itemTotal * 0.05;
                    itemTotal -= discount;
                }

                outFile << bookIt->title << "\t" << item.quantity << "\t"
                        << discount << "\t" << itemTotal << "\t";
            }
        }

        outFile << endl;

        outFile.close();
    } else {
        cerr << "Unable to open the file 'orders.txt' for writing." << endl;
    }
}





void viewOrders() {
        ifstream ordersFile("orders.txt");
        if (!ordersFile.is_open()) {
            cout << "Unable to open orders file." << endl;
            return;
        }

        string customerUsername;
        cout << "Enter your username: ";
        cin >> customerUsername;

        cout << "Customer Orders for " << customerUsername << ":" << endl;
        cout << "---------------------------------------------------------------------" << endl;
        cout << "| Order ID | Customer          | Book Name          | Quantity | Discount | Subtotal |" << endl;
        cout << "---------------------------------------------------------------------" << endl;

        while (true) {
            string orderId, customer, bookName, quantity, discount, subtotal;

            getline(ordersFile, orderId, '\t');
            if (ordersFile.eof()) {
                break; 
            }

            getline(ordersFile, customer, '\t');
            getline(ordersFile, bookName, '\t');
            getline(ordersFile, quantity, '\t');
            getline(ordersFile, discount, '\t');
            getline(ordersFile, subtotal);

            if (customer == customerUsername) {
                cout << "| " << setw(9) << orderId << " | " << setw(16) << customer << " | "
                     << setw(18) << bookName << " | " << setw(8) << quantity << " | "
                     << setw(9) << discount << " | " << setw(9) << subtotal << " |" << endl;
            }
        }

        cout << "---------------------------------------------------------------------" << endl;

        ordersFile.close();
    }






	

    void manageOrder() {
        cout << "Managing orders..." << endl;
    }

    void logout() {
        cout << "Customer logged out successfully!" << endl;
    }

    void saveCustomersToFile(const vector<Customer>& customers) {
        ofstream outFile("customers.txt");
        if (outFile.is_open()) {
            for (const auto& customer : customers) {
                outFile << customer.username << "\t" << customer.password << "\t" << customer.name << "\t"
                        << customer.address << "\t" << customer.mobile << endl;
            }
            outFile.close();
        } else {
            cerr << "Unable to open the file 'customers.txt' for writing." << endl;
        }
    }
};

void loadCustomersFromFile(vector<Customer>& customers) {
    ifstream inFile("customers.txt");
    if (inFile.is_open()) {
        string username, password, name, address, mobile;

        while (inFile >> username >> password >> name >> address >> mobile) {
            customers.push_back(Customer(username, password, name, address, mobile));
        }

        inFile.close();
    }
}

void loadBooksFromFile(vector<Book>& books) {
    ifstream inFile("books.txt");
    if (inFile.is_open()) {
        int id;
        string title, author, edition;
        double price;
        int public_year;
        int qty;

        while (inFile >> id >> title >> author >> price >> edition >> public_year >> qty) {
            books.push_back(Book(id, title, author, price, edition, public_year, qty));
        }

        inFile.close();
    }
}

int main() {
    Bookshop bookshop;
    Admin admin;
    CustomerManager customerManager;
    vector<Book> books;
    vector<Customer> customers;

    loadBooksFromFile(books);
    loadCustomersFromFile(customers);

    loadBooksFromFile(books);

    bookshop.displayInfo();

    cout << "Loading...";
    cout.flush();
    #ifdef _WIN32
        system("timeout /nobreak /t 3 >nul");
    #else
        system("sleep 3");
    #endif

    int choice;
    while (true) {
        cout << "\n\nMain Menu:" << endl;
        cout << "1. Admin Login" << endl;
        cout << "2. Customer Login" << endl;
        cout << "3. Exit" << endl;
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1: {
                string username, password;
                cout << "Enter Admin Username: ";
                cin >> username;
                cout << "Enter Admin Password: ";
                cin >> password;

                if (admin.login(username, password)) {
                    cout << "Admin login successful!" << endl;

                    int adminChoice;
                    do {
                        cout << "\nAdmin Menu:" << endl;
                        cout << "1. Add Books" << endl;
                        cout << "2. Show Books" << endl;
                        cout << "3. Customer Details" << endl;
                        cout << "4. Customer Orders" << endl;
                        cout << "5. Logout" << endl;
                        cout << "6. Exit" << endl;
                        cout << "Enter your choice: ";
                        cin >> adminChoice;

                        switch (adminChoice) {
                            case 1:
                                admin.addBook(books);
                                break;
                            case 2:
                                admin.showBooks(books);
                                break;
                            case 3:
                                admin.showCustomerDetails(customers);
                                break;
                            case 4:
                                admin.showCustomerOrders();
                                break;
                            case 5:
                                admin.logout();
                                cout << "Exiting Admin Menu." << endl;
                                break;
                            case 6:
                                admin.saveBooksToFile(books);
                                cout << "Exiting the program. Thank you for visiting NETHRA Bookshop!" << endl;
                                return 0;
                            default:
                                cout << "Invalid choice. Please enter a valid option." << endl;
                        }
                    } while (adminChoice != 5);
                } else {
                    cout << "Invalid credentials. Admin login failed." << endl;
                }
                break;
            }

            case 2: {
                string username, password;
                if (customerManager.signIn(username, password)) {
                    int customerChoice;
                    do {
                        cout << "\nCustomer Menu:" << endl;
                        cout << "1. View Books" << endl;
                        cout << "2. Place Order" << endl;
                        cout << "3. Manage Order" << endl;
                        cout << "4. Logout" << endl;
                        cout << "5. Exit" << endl;
                        cout << "Enter your choice: ";
                        cin >> customerChoice;

                        switch (customerChoice) {
                            case 1:
                                customerManager.viewBooks(books);
                                break;
                            case 2:
                                customerManager.placeOrder(books);
                                break;
                            case 3:
                                customerManager.viewOrders();
                                break;
                            case 4:
                                customerManager.logout();
                                cout << "Exiting Customer Menu." << endl;
                                break;
                            case 5:
                                cout << "Exiting the program. Thank you for visiting NETHRA Bookshop!" << endl;
                                return 0;
                            default:
                                cout << "Invalid choice. Please enter a valid option." << endl;
                        }
                    } while (customerChoice != 4);
                }
                break;
            }

            case 3:
                admin.saveBooksToFile(books);
                cout << "Exiting the program. Thank you for visiting NETHRA Bookshop!" << endl;
                return 0;
            default:
                cout << "Invalid choice. Please enter a valid option." << endl;
        }
    }

    return 0;
}
