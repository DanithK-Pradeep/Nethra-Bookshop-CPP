# Nethra Bookshop Management System

A dedicated **C++ Command Line Interface (CLI)** application designed to streamline the operations of a retail bookstore. This system automates inventory tracking, customer database management, and order processing using persistent file storage.

## 🚀 Key Features
* **Inventory Management**: Add, update, and track book stock levels, prices, and genres.
* **Customer Database**: Maintain detailed records of customer information and purchase history.
* **Order Processing**: Generate and log sales transactions with automated record-keeping.
* **File-Based Persistence**: Uses `.txt` files (`books.txt`, `customers.txt`, `orders.txt`) to ensure data is saved even after the program closes.
* **Search & Filter**: Quickly locate books by title, author, or category.

## 🛠️ Technical Stack
* **Language**: C++
* **Paradigm**: Object-Oriented Programming (OOP)
* **Storage**: Standard I/O File Handling (fstream)
* **Environment**: Compatible with any standard C++ compiler (GCC/G++, MinGW)

## 📂 File Structure
* `nethrabookshopcpp.cpp`: Main source code containing the logic and class structures.
* `books.txt`: Database for storing book inventory data.
* `customers.txt`: Database for storing registered customer details.
* `orders.txt`: Log of all processed sales transactions.
* `nethrabookshopcpp.exe`: The compiled executable for quick testing (Windows).

## 🔐 Security & Credentials
The system is protected by a hardcoded administrative login for management tasks.
* **Username**: `Admin`
* **Password**: `admin`

## ⚙️ Setup & Installation
1.  **Clone the Repository**:
    ```bash
    git clone https://github.com/DanithK-Pradeep/Nethra-Bookshop-CPP.git
    ```
2.  **Compile the Source**:
    Using a compiler like G++:
    ```bash
    g++ nethrabookshopcpp.cpp -o NethraBookshop
    ```
3.  **Run the Application**:
    ```bash
    ./NethraBookshop
    ```

## 📋 Usage
Upon launching, navigate through the numbered menu to:
1. View or manage the book inventory.
2. Register new customers or view the existing database.
3. Create new orders, which automatically updates the stock levels in `books.txt`.
