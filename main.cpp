
#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <cstring>
#include <algorithm>
#include <unordered_map>

using namespace std;

// Constants
const int MAX_USER_ID_LENGTH = 30;
const int MAX_PASSWORD_LENGTH = 30;
const int MAX_USERNAME_LENGTH = 30;
const int MAX_ISBN_LENGTH = 20;
const int MAX_BOOK_NAME_LENGTH = 60;
const int MAX_AUTHOR_LENGTH = 60;
const int MAX_KEYWORD_LENGTH = 60;
const int MAX_QUANTITY_LENGTH = 10;
const int MAX_PRICE_LENGTH = 13;

// File names
const string ACCOUNT_FILE = "accounts.dat";
const string BOOK_FILE = "books.dat";
const string FINANCE_FILE = "finance.dat";
const string LOG_FILE = "system.log";

// Account structure
struct Account {
    char user_id[MAX_USER_ID_LENGTH + 1];
    char password[MAX_PASSWORD_LENGTH + 1];
    char username[MAX_USERNAME_LENGTH + 1];
    int privilege;
    
    Account() {
        memset(user_id, 0, sizeof(user_id));
        memset(password, 0, sizeof(password));
        memset(username, 0, sizeof(username));
        privilege = 0;
    }
    
    Account(const string& uid, const string& pwd, const string& uname, int priv) {
        memset(user_id, 0, sizeof(user_id));
        memset(password, 0, sizeof(password));
        memset(username, 0, sizeof(username));
        strncpy(user_id, uid.c_str(), MAX_USER_ID_LENGTH);
        strncpy(password, pwd.c_str(), MAX_PASSWORD_LENGTH);
        strncpy(username, uname.c_str(), MAX_USERNAME_LENGTH);
        user_id[MAX_USER_ID_LENGTH] = '\0';
        password[MAX_PASSWORD_LENGTH] = '\0';
        username[MAX_USERNAME_LENGTH] = '\0';
        privilege = priv;
    }
};

// Book structure
struct Book {
    char isbn[MAX_ISBN_LENGTH + 1];
    char book_name[MAX_BOOK_NAME_LENGTH + 1];
    char author[MAX_AUTHOR_LENGTH + 1];
    char keyword[MAX_KEYWORD_LENGTH + 1];
    double price;
    int quantity;
    
    Book() {
        memset(isbn, 0, sizeof(isbn));
        memset(book_name, 0, sizeof(book_name));
        memset(author, 0, sizeof(author));
        memset(keyword, 0, sizeof(keyword));
        price = 0.0;
        quantity = 0;
    }
    
    Book(const string& isbn_str) {
        memset(isbn, 0, sizeof(isbn));
        memset(book_name, 0, sizeof(book_name));
        memset(author, 0, sizeof(author));
        memset(keyword, 0, sizeof(keyword));
        strncpy(isbn, isbn_str.c_str(), MAX_ISBN_LENGTH);
        price = 0.0;
        quantity = 0;
    }
};

// Finance record structure
struct FinanceRecord {
    double income;
    double expense;
    
    FinanceRecord() : income(0.0), expense(0.0) {}
    FinanceRecord(double inc, double exp) : income(inc), expense(exp) {}
};

// Login stack entry
struct LoginEntry {
    char user_id[MAX_USER_ID_LENGTH + 1];
    int privilege;
    char selected_isbn[MAX_ISBN_LENGTH + 1];
    
    LoginEntry() {
        memset(user_id, 0, sizeof(user_id));
        privilege = 0;
        memset(selected_isbn, 0, sizeof(selected_isbn));
    }
    
    LoginEntry(const string& uid, int priv) {
        strncpy(user_id, uid.c_str(), MAX_USER_ID_LENGTH);
        privilege = priv;
        memset(selected_isbn, 0, sizeof(selected_isbn));
    }
};

class BookstoreSystem {
private:
    vector<LoginEntry> login_stack;
    vector<FinanceRecord> finance_records;
    
    // Helper functions
    bool validateUserID(const string& user_id);
    bool validatePassword(const string& password);
    bool validateUsername(const string& username);
    bool validateISBN(const string& isbn);
    bool validateBookName(const string& book_name);
    bool validateAuthor(const string& author);
    bool validateKeyword(const string& keyword);
    bool validateQuantity(const string& quantity);
    bool validatePrice(const string& price);
    bool validatePrivilege(const string& privilege);
    
    // File operations
    void saveAccount(const Account& account);
    Account* findAccount(const string& user_id);
    void saveBook(const Book& book);
    Book* findBook(const string& isbn);
    void saveFinanceRecord(const FinanceRecord& record);
    
    // Command implementations
    void cmdSu(const vector<string>& args);
    void cmdLogout(const vector<string>& args);
    void cmdRegister(const vector<string>& args);
    void cmdPasswd(const vector<string>& args);
    void cmdUseradd(const vector<string>& args);
    void cmdDelete(const vector<string>& args);
    void cmdShow(const vector<string>& args);
    void cmdBuy(const vector<string>& args);
    void cmdSelect(const vector<string>& args);
    void cmdModify(const vector<string>& args);
    void cmdImport(const vector<string>& args);
    void cmdShowFinance(const vector<string>& args);
    void cmdLog(const vector<string>& args);
    void cmdReportFinance(const vector<string>& args);
    void cmdReportEmployee(const vector<string>& args);
    
    // Parse functions
    vector<string> parseCommand(const string& line);
    vector<pair<string, string>> parseModifyArgs(const vector<string>& args);
    
public:
    BookstoreSystem();
    ~BookstoreSystem();
    
    void initialize();
    void run();
    void processCommand(const string& line);
    
    int getCurrentPrivilege() const;
    string getCurrentUser() const;
    string getSelectedISBN() const;
};

// Validation functions
bool BookstoreSystem::validateUserID(const string& user_id) {
    if (user_id.empty() || user_id.length() > MAX_USER_ID_LENGTH) return false;
    for (char c : user_id) {
        if (!isalnum(c) && c != '_') return false;
    }
    return true;
}

bool BookstoreSystem::validatePassword(const string& password) {
    if (password.empty() || password.length() > MAX_PASSWORD_LENGTH) return false;
    for (char c : password) {
        if (!isalnum(c) && c != '_') return false;
    }
    return true;
}

bool BookstoreSystem::validateUsername(const string& username) {
    if (username.empty() || username.length() > MAX_USERNAME_LENGTH) return false;
    for (char c : username) {
        if (iscntrl(c)) return false;
    }
    return true;
}

bool BookstoreSystem::validateISBN(const string& isbn) {
    if (isbn.empty() || isbn.length() > MAX_ISBN_LENGTH) return false;
    for (char c : isbn) {
        if (iscntrl(c)) return false;
    }
    return true;
}

bool BookstoreSystem::validateBookName(const string& book_name) {
    if (book_name.empty() || book_name.length() > MAX_BOOK_NAME_LENGTH) return false;
    for (char c : book_name) {
        if (iscntrl(c) || c == '"') return false;
    }
    return true;
}

bool BookstoreSystem::validateAuthor(const string& author) {
    if (author.empty() || author.length() > MAX_AUTHOR_LENGTH) return false;
    for (char c : author) {
        if (iscntrl(c) || c == '"') return false;
    }
    return true;
}

bool BookstoreSystem::validateKeyword(const string& keyword) {
    if (keyword.empty() || keyword.length() > MAX_KEYWORD_LENGTH) return false;
    for (char c : keyword) {
        if (iscntrl(c) || c == '"') return false;
    }
    return true;
}

bool BookstoreSystem::validateQuantity(const string& quantity) {
    if (quantity.empty() || quantity.length() > MAX_QUANTITY_LENGTH) return false;
    for (char c : quantity) {
        if (!isdigit(c)) return false;
    }
    if (quantity.length() > 1 && quantity[0] == '0') return false; // No leading zeros
    return true;
}

bool BookstoreSystem::validatePrice(const string& price) {
    if (price.empty() || price.length() > MAX_PRICE_LENGTH) return false;
    bool dot_found = false;
    for (char c : price) {
        if (c == '.') {
            if (dot_found) return false;
            dot_found = true;
        } else if (!isdigit(c)) {
            return false;
        }
    }
    return true;
}

bool BookstoreSystem::validatePrivilege(const string& privilege) {
    if (privilege.length() != 1) return false;
    char c = privilege[0];
    return c == '1' || c == '3' || c == '7';
}

// File operations
void BookstoreSystem::saveAccount(const Account& account) {
    ofstream file(ACCOUNT_FILE, ios::binary | ios::app);
    if (file.is_open()) {
        file.write(reinterpret_cast<const char*>(&account), sizeof(Account));
        file.close();
    }
}

Account* BookstoreSystem::findAccount(const string& user_id) {
    ifstream file(ACCOUNT_FILE, ios::binary);
    if (!file.is_open()) return nullptr;
    
    static Account account;
    while (file.read(reinterpret_cast<char*>(&account), sizeof(Account))) {
        if (string(account.user_id) == user_id) {
            file.close();
            return &account;
        }
    }
    file.close();
    return nullptr;
}

void BookstoreSystem::saveBook(const Book& book) {
    // Check if book already exists
    vector<Book> books;
    ifstream file(BOOK_FILE, ios::binary);
    if (file.is_open()) {
        Book temp;
        while (file.read(reinterpret_cast<char*>(&temp), sizeof(Book))) {
            if (string(temp.isbn) != string(book.isbn)) {
                books.push_back(temp);
            }
        }
        file.close();
    }
    
    // Add the updated/new book
    books.push_back(book);
    
    // Write all books back
    ofstream outfile(BOOK_FILE, ios::binary);
    if (outfile.is_open()) {
        for (const auto& b : books) {
            outfile.write(reinterpret_cast<const char*>(&b), sizeof(Book));
        }
        outfile.close();
    }
}

Book* BookstoreSystem::findBook(const string& isbn) {
    ifstream file(BOOK_FILE, ios::binary);
    if (!file.is_open()) return nullptr;
    
    static Book book;
    while (file.read(reinterpret_cast<char*>(&book), sizeof(Book))) {
        if (string(book.isbn) == isbn) {
            file.close();
            return &book;
        }
    }
    file.close();
    return nullptr;
}

void BookstoreSystem::saveFinanceRecord(const FinanceRecord& record) {
    ofstream file(FINANCE_FILE, ios::binary | ios::app);
    if (file.is_open()) {
        file.write(reinterpret_cast<const char*>(&record), sizeof(FinanceRecord));
        file.close();
    }
}

// Get current state functions
int BookstoreSystem::getCurrentPrivilege() const {
    if (login_stack.empty()) return 0;
    return login_stack.back().privilege;
}

string BookstoreSystem::getCurrentUser() const {
    if (login_stack.empty()) return "";
    return string(login_stack.back().user_id);
}

string BookstoreSystem::getSelectedISBN() const {
    if (login_stack.empty()) return "";
    return string(login_stack.back().selected_isbn);
}

// Constructor and initialization
BookstoreSystem::BookstoreSystem() {
    initialize();
}

BookstoreSystem::~BookstoreSystem() {
    // Cleanup if needed
}

void BookstoreSystem::initialize() {
    // Check if root account exists, create if not
    if (!findAccount("root")) {
        Account root("root", "sjtu", "root", 7);
        saveAccount(root);
    }
    
    // Load finance records
    ifstream file(FINANCE_FILE, ios::binary);
    if (file.is_open()) {
        FinanceRecord record;
        while (file.read(reinterpret_cast<char*>(&record), sizeof(FinanceRecord))) {
            finance_records.push_back(record);
        }
        file.close();
    }
}

// Parse command line
vector<string> BookstoreSystem::parseCommand(const string& line) {
    vector<string> args;
    stringstream ss(line);
    string arg;
    
    while (ss >> arg) {
        args.push_back(arg);
    }
    
    return args;
}

// Parse modify arguments
vector<pair<string, string>> BookstoreSystem::parseModifyArgs(const vector<string>& args) {
    vector<pair<string, string>> result;
    
    for (size_t i = 1; i < args.size(); ++i) {
        const string& arg = args[i];
        size_t pos = arg.find('=');
        
        if (pos != string::npos) {
            string key = arg.substr(0, pos);
            string value = arg.substr(pos + 1);
            
            // Handle quoted values
            if ((key == "-name" || key == "-author" || key == "-keyword") && 
                value.length() >= 2 && value.front() == '"' && value.back() == '"') {
                value = value.substr(1, value.length() - 2);
            }
            
            result.push_back({key, value});
        }
    }
    
    return result;
}

// Account System Commands
void BookstoreSystem::cmdSu(const vector<string>& args) {
    if (args.size() < 2 || args.size() > 3) {
        cout << "Invalid" << endl;
        return;
    }
    
    string user_id = args[1];
    string password = "";
    
    if (args.size() == 3) {
        password = args[2];
    }
    
    if (!validateUserID(user_id)) {
        cout << "Invalid" << endl;
        return;
    }
    
    Account* account = findAccount(user_id);
    if (!account) {
        cout << "Invalid" << endl;
        return;
    }
    
    int current_privilege = getCurrentPrivilege();
    
    // Check password requirements
    if (password.empty()) {
        if (current_privilege <= account->privilege) {
            cout << "Invalid" << endl;
            return;
        }
    } else {
        if (password != string(account->password)) {
            cout << "Invalid" << endl;
            return;
        }
    }
    
    // Login successful
    LoginEntry entry(user_id, account->privilege);
    login_stack.push_back(entry);
}

void BookstoreSystem::cmdLogout(const vector<string>& args) {
    if (args.size() != 1) {
        cout << "Invalid" << endl;
        return;
    }
    
    if (login_stack.empty()) {
        cout << "Invalid" << endl;
        return;
    }
    
    login_stack.pop_back();
}

void BookstoreSystem::cmdRegister(const vector<string>& args) {
    if (args.size() != 4) {
        cout << "Invalid" << endl;
        return;
    }
    
    string user_id = args[1];
    string password = args[2];
    string username = args[3];
    
    if (!validateUserID(user_id) || !validatePassword(password) || !validateUsername(username)) {
        cout << "Invalid" << endl;
        return;
    }
    
    if (findAccount(user_id)) {
        cout << "Invalid" << endl;
        return;
    }
    
    Account new_account(user_id, password, username, 1);
    saveAccount(new_account);
}

void BookstoreSystem::cmdPasswd(const vector<string>& args) {
    if (args.size() < 3 || args.size() > 4) {
        cout << "Invalid" << endl;
        return;
    }
    
    string user_id = args[1];
    string new_password = args.back();
    
    if (!validateUserID(user_id) || !validatePassword(new_password)) {
        cout << "Invalid" << endl;
        return;
    }
    
    Account* account = findAccount(user_id);
    if (!account) {
        cout << "Invalid" << endl;
        return;
    }
    
    int current_privilege = getCurrentPrivilege();
    string current_user = getCurrentUser();
    
    // Check current password if needed
    if (args.size() == 4) {
        string current_password = args[2];
        if (current_password != string(account->password)) {
            cout << "Invalid" << endl;
            return;
        }
    } else {
        // No current password provided, must be root changing own password or root changing others
        if (current_privilege != 7) {
            cout << "Invalid" << endl;
            return;
        }
    }
    
    // Update password (need to rewrite the entire file)
    vector<Account> accounts;
    ifstream file(ACCOUNT_FILE, ios::binary);
    if (file.is_open()) {
        Account temp;
        while (file.read(reinterpret_cast<char*>(&temp), sizeof(Account))) {
            if (string(temp.user_id) == user_id) {
                strncpy(temp.password, new_password.c_str(), MAX_PASSWORD_LENGTH);
                temp.password[MAX_PASSWORD_LENGTH] = '\0'; // Ensure null termination
            }
            accounts.push_back(temp);
        }
        file.close();
    }
    
    // Write back all accounts
    ofstream outfile(ACCOUNT_FILE, ios::binary);
    if (outfile.is_open()) {
        for (const auto& acc : accounts) {
            outfile.write(reinterpret_cast<const char*>(&acc), sizeof(Account));
        }
        outfile.close();
    }
}

void BookstoreSystem::cmdUseradd(const vector<string>& args) {
    if (args.size() != 5) {
        cout << "Invalid" << endl;
        return;
    }
    
    string user_id = args[1];
    string password = args[2];
    string privilege_str = args[3];
    string username = args[4];
    
    if (!validateUserID(user_id) || !validatePassword(password) || 
        !validatePrivilege(privilege_str) || !validateUsername(username)) {
        cout << "Invalid" << endl;
        return;
    }
    
    int privilege = stoi(privilege_str);
    int current_privilege = getCurrentPrivilege();
    
    if (privilege >= current_privilege) {
        cout << "Invalid" << endl;
        return;
    }
    
    if (findAccount(user_id)) {
        cout << "Invalid" << endl;
        return;
    }
    
    Account new_account(user_id, password, username, privilege);
    saveAccount(new_account);
}

void BookstoreSystem::cmdDelete(const vector<string>& args) {
    if (args.size() != 2) {
        cout << "Invalid" << endl;
        return;
    }
    
    string user_id = args[1];
    
    if (!validateUserID(user_id)) {
        cout << "Invalid" << endl;
        return;
    }
    
    if (!findAccount(user_id)) {
        cout << "Invalid" << endl;
        return;
    }
    
    // Check if user is logged in
    for (const auto& entry : login_stack) {
        if (string(entry.user_id) == user_id) {
            cout << "Invalid" << endl;
            return;
        }
    }
    
    // Remove account (rewrite file)
    vector<Account> accounts;
    ifstream file(ACCOUNT_FILE, ios::binary);
    if (file.is_open()) {
        Account temp;
        while (file.read(reinterpret_cast<char*>(&temp), sizeof(Account))) {
            if (string(temp.user_id) != user_id) {
                accounts.push_back(temp);
            }
        }
        file.close();
    }
    
    // Write back remaining accounts
    ofstream outfile(ACCOUNT_FILE, ios::binary);
    if (outfile.is_open()) {
        for (const auto& acc : accounts) {
            outfile.write(reinterpret_cast<const char*>(&acc), sizeof(Account));
        }
        outfile.close();
    }
}

// Book System Commands
void BookstoreSystem::cmdShow(const vector<string>& args) {
    if (getCurrentPrivilege() < 1) {
        cout << "Invalid" << endl;
        return;
    }
    
    vector<Book> books;
    ifstream file(BOOK_FILE, ios::binary);
    if (file.is_open()) {
        Book book;
        while (file.read(reinterpret_cast<char*>(&book), sizeof(Book))) {
            books.push_back(book);
        }
        file.close();
    }
    
    // Filter books based on arguments
    vector<Book> filtered_books;
    
    if (args.size() == 1) {
        // Show all books
        filtered_books = books;
    } else if (args.size() == 2) {
        string arg = args[1];
        if (arg.find("-ISBN=") == 0) {
            string isbn = arg.substr(6);
            if (!validateISBN(isbn)) {
                cout << "Invalid" << endl;
                return;
            }
            for (const auto& book : books) {
                if (string(book.isbn) == isbn) {
                    filtered_books.push_back(book);
                }
            }
        } else if (arg.find("-name=") == 0) {
            string name = arg.substr(7);
            if (name.length() >= 2 && name.front() == '"' && name.back() == '"') {
                name = name.substr(1, name.length() - 2);
            }
            if (!validateBookName(name)) {
                cout << "Invalid" << endl;
                return;
            }
            for (const auto& book : books) {
                if (string(book.book_name) == name) {
                    filtered_books.push_back(book);
                }
            }
        } else if (arg.find("-author=") == 0) {
            string author = arg.substr(9);
            if (author.length() >= 2 && author.front() == '"' && author.back() == '"') {
                author = author.substr(1, author.length() - 2);
            }
            if (!validateAuthor(author)) {
                cout << "Invalid" << endl;
                return;
            }
            for (const auto& book : books) {
                if (string(book.author) == author) {
                    filtered_books.push_back(book);
                }
            }
        } else if (arg.find("-keyword=") == 0) {
            string keyword = arg.substr(10);
            if (keyword.length() >= 2 && keyword.front() == '"' && keyword.back() == '"') {
                keyword = keyword.substr(1, keyword.length() - 2);
            }
            if (!validateKeyword(keyword) || keyword.find('|') != string::npos) {
                cout << "Invalid" << endl;
                return;
            }
            for (const auto& book : books) {
                string book_keywords = string(book.keyword);
                if (book_keywords.find(keyword) != string::npos) {
                    // Check if it's a whole word match
                    size_t pos = book_keywords.find(keyword);
                    bool whole_word = true;
                    if (pos > 0 && book_keywords[pos-1] != '|') whole_word = false;
                    if (pos + keyword.length() < book_keywords.length() && 
                        book_keywords[pos + keyword.length()] != '|') whole_word = false;
                    if (whole_word) {
                        filtered_books.push_back(book);
                    }
                }
            }
        } else {
            cout << "Invalid" << endl;
            return;
        }
    } else {
        cout << "Invalid" << endl;
        return;
    }
    
    // Sort by ISBN
    sort(filtered_books.begin(), filtered_books.end(), 
         [](const Book& a, const Book& b) {
             return string(a.isbn) < string(b.isbn);
         });
    
    // Output results
    for (const auto& book : filtered_books) {
        cout << book.isbn << "\t" << book.book_name << "\t" 
             << book.author << "\t" << book.keyword << "\t"
             << fixed << setprecision(2) << book.price << "\t"
             << book.quantity << endl;
    }
    
    if (filtered_books.empty()) {
        cout << endl;
    }
}

void BookstoreSystem::cmdBuy(const vector<string>& args) {
    if (getCurrentPrivilege() < 1) {
        cout << "Invalid" << endl;
        return;
    }
    
    if (args.size() != 3) {
        cout << "Invalid" << endl;
        return;
    }
    
    string isbn = args[1];
    string quantity_str = args[2];
    
    if (!validateISBN(isbn) || !validateQuantity(quantity_str)) {
        cout << "Invalid" << endl;
        return;
    }
    
    int quantity = stoi(quantity_str);
    if (quantity <= 0) {
        cout << "Invalid" << endl;
        return;
    }
    
    Book* book = findBook(isbn);
    if (!book) {
        cout << "Invalid" << endl;
        return;
    }
    
    if (book->quantity < quantity) {
        cout << "Invalid" << endl;
        return;
    }
    
    // Calculate total cost
    double total_cost = book->price * quantity;
    
    // Update book quantity
    book->quantity -= quantity;
    saveBook(*book);
    
    // Record finance transaction (income)
    FinanceRecord record(total_cost, 0.0);
    saveFinanceRecord(record);
    finance_records.push_back(record);
    
    // Output total cost
    cout << fixed << setprecision(2) << total_cost << endl;
}

void BookstoreSystem::cmdSelect(const vector<string>& args) {
    if (getCurrentPrivilege() < 3) {
        cout << "Invalid" << endl;
        return;
    }
    
    if (args.size() != 2) {
        cout << "Invalid" << endl;
        return;
    }
    
    string isbn = args[1];
    
    if (!validateISBN(isbn)) {
        cout << "Invalid" << endl;
        return;
    }
    
    // Check if book exists, create if not
    Book* book = findBook(isbn);
    if (!book) {
        Book new_book(isbn);
        saveBook(new_book);
    }
    
    // Set selected ISBN for current user
    if (!login_stack.empty()) {
        strncpy(login_stack.back().selected_isbn, isbn.c_str(), MAX_ISBN_LENGTH);
    }
}

void BookstoreSystem::cmdModify(const vector<string>& args) {
    if (getCurrentPrivilege() < 3) {
        cout << "Invalid" << endl;
        return;
    }
    
    if (args.size() < 2) {
        cout << "Invalid" << endl;
        return;
    }
    
    string selected_isbn = getSelectedISBN();
    if (selected_isbn.empty()) {
        cout << "Invalid" << endl;
        return;
    }
    
    Book* book = findBook(selected_isbn);
    if (!book) {
        cout << "Invalid" << endl;
        return;
    }
    
    // Parse modify arguments
    vector<pair<string, string>> modify_args = parseModifyArgs(args);
    
    // Check for duplicate parameters
    vector<string> seen_params;
    for (const auto& arg : modify_args) {
        if (find(seen_params.begin(), seen_params.end(), arg.first) != seen_params.end()) {
            cout << "Invalid" << endl;
            return;
        }
        seen_params.push_back(arg.first);
    }
    
    // Apply modifications
    Book updated_book = *book;
    
    for (const auto& arg : modify_args) {
        if (arg.first == "-ISBN") {
            string new_isbn = arg.second;
            if (!validateISBN(new_isbn)) {
                cout << "Invalid" << endl;
                return;
            }
            if (new_isbn == selected_isbn) {
                cout << "Invalid" << endl;
                return;
            }
            if (findBook(new_isbn)) {
                cout << "Invalid" << endl;
                return;
            }
            strncpy(updated_book.isbn, new_isbn.c_str(), MAX_ISBN_LENGTH);
        } else if (arg.first == "-name") {
            if (!validateBookName(arg.second)) {
                cout << "Invalid" << endl;
                return;
            }
            strncpy(updated_book.book_name, arg.second.c_str(), MAX_BOOK_NAME_LENGTH);
        } else if (arg.first == "-author") {
            if (!validateAuthor(arg.second)) {
                cout << "Invalid" << endl;
                return;
            }
            strncpy(updated_book.author, arg.second.c_str(), MAX_AUTHOR_LENGTH);
        } else if (arg.first == "-keyword") {
            if (!validateKeyword(arg.second)) {
                cout << "Invalid" << endl;
                return;
            }
            // Check for duplicate keywords
            string keywords = arg.second;
            vector<string> keyword_list;
            stringstream ss(keywords);
            string keyword;
            while (getline(ss, keyword, '|')) {
                if (find(keyword_list.begin(), keyword_list.end(), keyword) != keyword_list.end()) {
                    cout << "Invalid" << endl;
                    return;
                }
                keyword_list.push_back(keyword);
            }
            strncpy(updated_book.keyword, keywords.c_str(), MAX_KEYWORD_LENGTH);
        } else if (arg.first == "-price") {
            if (!validatePrice(arg.second)) {
                cout << "Invalid" << endl;
                return;
            }
            updated_book.price = stod(arg.second);
        } else {
            cout << "Invalid" << endl;
            return;
        }
    }
    
    // Save updated book
    saveBook(updated_book);
    
    // Update selected ISBN if it changed
    if (selected_isbn != string(updated_book.isbn) && !login_stack.empty()) {
        strncpy(login_stack.back().selected_isbn, updated_book.isbn, MAX_ISBN_LENGTH);
    }
}

void BookstoreSystem::cmdImport(const vector<string>& args) {
    if (getCurrentPrivilege() < 3) {
        cout << "Invalid" << endl;
        return;
    }
    
    if (args.size() != 3) {
        cout << "Invalid" << endl;
        return;
    }
    
    string selected_isbn = getSelectedISBN();
    if (selected_isbn.empty()) {
        cout << "Invalid" << endl;
        return;
    }
    
    string quantity_str = args[1];
    string total_cost_str = args[2];
    
    if (!validateQuantity(quantity_str) || !validatePrice(total_cost_str)) {
        cout << "Invalid" << endl;
        return;
    }
    
    int quantity = stoi(quantity_str);
    double total_cost = stod(total_cost_str);
    
    if (quantity <= 0 || total_cost <= 0) {
        cout << "Invalid" << endl;
        return;
    }
    
    Book* book = findBook(selected_isbn);
    if (!book) {
        cout << "Invalid" << endl;
        return;
    }
    
    // Update book quantity
    book->quantity += quantity;
    saveBook(*book);
    
    // Record finance transaction (expense)
    FinanceRecord record(0.0, total_cost);
    saveFinanceRecord(record);
    finance_records.push_back(record);
}

// Finance/Log System Commands
void BookstoreSystem::cmdShowFinance(const vector<string>& args) {
    if (getCurrentPrivilege() < 7) {
        cout << "Invalid" << endl;
        return;
    }
    
    if (args.size() > 2) {
        cout << "Invalid" << endl;
        return;
    }
    
    double total_income = 0.0;
    double total_expense = 0.0;
    
    if (args.size() == 1) {
        // Show all transactions
        for (const auto& record : finance_records) {
            total_income += record.income;
            total_expense += record.expense;
        }
    } else {
        // Show last N transactions
        string count_str = args[1];
        if (!validateQuantity(count_str)) {
            cout << "Invalid" << endl;
            return;
        }
        
        int count = stoi(count_str);
        if (count == 0) {
            cout << endl;
            return;
        }
        
        if (count > finance_records.size()) {
            cout << "Invalid" << endl;
            return;
        }
        
        int start_idx = finance_records.size() - count;
        for (int i = start_idx; i < finance_records.size(); ++i) {
            total_income += finance_records[i].income;
            total_expense += finance_records[i].expense;
        }
    }
    
    cout << "+ " << fixed << setprecision(2) << total_income 
         << " - " << fixed << setprecision(2) << total_expense << endl;
}

void BookstoreSystem::cmdLog(const vector<string>& args) {
    if (getCurrentPrivilege() < 7) {
        cout << "Invalid" << endl;
        return;
    }
    
    if (args.size() != 1) {
        cout << "Invalid" << endl;
        return;
    }
    
    // Simple log output - can be enhanced
    cout << "System Log:" << endl;
    cout << "Total transactions: " << finance_records.size() << endl;
    
    double total_income = 0.0;
    double total_expense = 0.0;
    for (const auto& record : finance_records) {
        total_income += record.income;
        total_expense += record.expense;
    }
    
    cout << "Total income: " << fixed << setprecision(2) << total_income << endl;
    cout << "Total expense: " << fixed << setprecision(2) << total_expense << endl;
}

void BookstoreSystem::cmdReportFinance(const vector<string>& args) {
    if (getCurrentPrivilege() < 7) {
        cout << "Invalid" << endl;
        return;
    }
    
    if (args.size() != 1) {
        cout << "Invalid" << endl;
        return;
    }
    
    // Simple finance report
    cout << "=== Finance Report ===" << endl;
    
    double total_income = 0.0;
    double total_expense = 0.0;
    for (const auto& record : finance_records) {
        total_income += record.income;
        total_expense += record.expense;
    }
    
    cout << "Total Income: " << fixed << setprecision(2) << total_income << endl;
    cout << "Total Expense: " << fixed << setprecision(2) << total_expense << endl;
    cout << "Net Profit: " << fixed << setprecision(2) << (total_income - total_expense) << endl;
    cout << "Number of Transactions: " << finance_records.size() << endl;
}

void BookstoreSystem::cmdReportEmployee(const vector<string>& args) {
    if (getCurrentPrivilege() < 7) {
        cout << "Invalid" << endl;
        return;
    }
    
    if (args.size() != 1) {
        cout << "Invalid" << endl;
        return;
    }
    
    // Simple employee report
    cout << "=== Employee Work Report ===" << endl;
    cout << "Current logged in users: " << login_stack.size() << endl;
    for (size_t i = 0; i < login_stack.size(); ++i) {
        cout << i + 1 << ". " << login_stack[i].user_id 
             << " (Privilege: " << login_stack[i].privilege << ")" << endl;
        if (strlen(login_stack[i].selected_isbn) > 0) {
            cout << "   Selected book: " << login_stack[i].selected_isbn << endl;
        }
    }
}

// Main command processing
void BookstoreSystem::processCommand(const string& line) {
    if (line.empty()) {
        return; // Empty line, no output
    }
    
    vector<string> args = parseCommand(line);
    if (args.empty()) {
        return; // Line with only spaces
    }
    
    string command = args[0];
    
    if (command == "quit" || command == "exit") {
        exit(0);
    } else if (command == "su") {
        cmdSu(args);
    } else if (command == "logout") {
        cmdLogout(args);
    } else if (command == "register") {
        cmdRegister(args);
    } else if (command == "passwd") {
        cmdPasswd(args);
    } else if (command == "useradd") {
        cmdUseradd(args);
    } else if (command == "delete") {
        cmdDelete(args);
    } else if (command == "show") {
        if (args.size() > 1 && args[1] == "finance") {
            cmdShowFinance(vector<string>(args.begin() + 1, args.end()));
        } else {
            cmdShow(args);
        }
    } else if (command == "buy") {
        cmdBuy(args);
    } else if (command == "select") {
        cmdSelect(args);
    } else if (command == "modify") {
        cmdModify(args);
    } else if (command == "import") {
        cmdImport(args);
    } else if (command == "log") {
        cmdLog(args);
    } else if (command == "report") {
        if (args.size() >= 2) {
            if (args[1] == "finance") {
                cmdReportFinance(args);
            } else if (args[1] == "employee") {
                cmdReportEmployee(args);
            } else {
                cout << "Invalid" << endl;
            }
        } else {
            cout << "Invalid" << endl;
        }
    } else {
        cout << "Invalid" << endl;
    }
}

void BookstoreSystem::run() {
    string line;
    while (getline(cin, line)) {
        processCommand(line);
    }
}

// Main function
int main() {
    BookstoreSystem system;
    system.run();
    return 0;
}
