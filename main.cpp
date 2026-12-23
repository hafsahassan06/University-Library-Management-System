#include <iostream>
#include <fstream>
#include <string>
#include <cctype>
#include <cstdlib>
using namespace std;


// ---------------------------------------------------------
//  Constants
// ---------------------------------------------------------

const int MAX_BOOKS = 100;
const int MAX_USERS = 100;
const int TABLE_SIZE = 101;
const int CATEGORY_COUNT = 5;

const string categoryNames[CATEGORY_COUNT] =
{
    "Programming", "DataStructures", "Algorithms", "Database", "AI"
};

// ---------------------------------------------------------
//  Structures
// ---------------------------------------------------------

struct QueueNode
{
    int userId;
    QueueNode* next;
};

struct HistoryNode
{
    string record;
    HistoryNode* next;
};

struct Book
{
    int id;
    string title;
    string author;
    int year;
    int category;
    int borrowedBy;             // 0 means the book is available
    QueueNode* queueFront;      // waiting users for this book
    QueueNode* queueRear;
};

struct User
{
    int id;
    string name;
};

struct HashNode
{
    int bookId;
    int bookIndex;
    HashNode* next;
};

struct HuffmanNode
{
    char character;
    int frequency;
    HuffmanNode* left;
    HuffmanNode* right;
};


// ---------------------------------------------------------
//  Global data
// ---------------------------------------------------------

Book books[MAX_BOOKS];
User users[MAX_USERS];
int bookCount = 0;
int userCount = 0;

HashNode* hashTable[TABLE_SIZE] = {NULL};

HistoryNode* historyHead = NULL;
HistoryNode* historyTail = NULL;

int categoryGraph[CATEGORY_COUNT][CATEGORY_COUNT] = {0};


// ---------------------------------------------------------
//  Input helpers
// ---------------------------------------------------------

string readText(string message)
{
    string text;
    cout << message;

    if (!getline(cin, text))
        exit(0);

    return text;
}

int readNumber(string message)
{
    while (true)
    {
        string text = readText(message);
        bool isValid = !text.empty() && text.length() < 9;

        for (char letter : text)
        {
            if (!isdigit(letter))
                isValid = false;
        }

        if (isValid)
            return stoi(text);

        cout << "Please enter a number.\n";
    }
}

string toLowerCase(string text)
{
    for (char &letter : text)
        letter = tolower(letter);

    return text;
}


// ---------------------------------------------------------
//  Hash table (search by Book ID)
// ---------------------------------------------------------

int findBookIndex(int bookId)
{
    HashNode* current = hashTable[bookId % TABLE_SIZE];

    while (current != NULL)
    {
        if (current->bookId == bookId)
            return current->bookIndex;

        current = current->next;
    }

    return -1;
}


// ---------------------------------------------------------
//  Books and users
// ---------------------------------------------------------

int findUserIndex(int userId)
{
    for (int i = 0; i < userCount; i++)
    {
        if (users[i].id == userId)
            return i;
    }

    return -1;
}

void addBook(int id, string title, string author, int year, int category)
{
    if (bookCount == MAX_BOOKS || id <= 0 || findBookIndex(id) != -1)
    {
        cout << "Cannot add: library full or invalid/duplicate ID.\n";
        return;
    }

    books[bookCount] = {id, title, author, year, category, 0, NULL, NULL};

    int slot = id % TABLE_SIZE;
    hashTable[slot] = new HashNode{id, bookCount, hashTable[slot]};

    bookCount++;
}

void addUser(int id, string name)
{
    if (userCount == MAX_USERS || id <= 0 || findUserIndex(id) != -1)
    {
        cout << "Cannot add: list full or invalid/duplicate ID.\n";
        return;
    }

    users[userCount] = {id, name};
    userCount++;
}

void printBook(Book book)
{
    cout << book.id << " | "
         << book.title << " | "
         << book.author << " | "
         << book.year << " | "
         << categoryNames[book.category] << " | ";

    if (book.borrowedBy == 0)
        cout << "Available\n";
    else
        cout << "Borrowed by user " << book.borrowedBy << "\n";
}


// ---------------------------------------------------------
//  Merge sort (sortBy: 1 = year, 2 = title, 3 = author)
// ---------------------------------------------------------

bool isBefore(Book first, Book second, int sortBy)
{
    if (sortBy == 1)
        return first.year < second.year;

    if (sortBy == 2)
        return toLowerCase(first.title) < toLowerCase(second.title);

    return toLowerCase(first.author) < toLowerCase(second.author);
}

void mergeHalves(Book list[], int low, int middle, int high, int sortBy)
{
    Book merged[MAX_BOOKS];
    int left = low;
    int right = middle + 1;
    int count = 0;

    while (left <= middle && right <= high)
    {
        if (isBefore(list[right], list[left], sortBy))
            merged[count++] = list[right++];
        else
            merged[count++] = list[left++];
    }

    while (left <= middle)
        merged[count++] = list[left++];

    while (right <= high)
        merged[count++] = list[right++];

    for (int i = 0; i < count; i++)
        list[low + i] = merged[i];
}

void mergeSort(Book list[], int low, int high, int sortBy)
{
    if (low >= high)
        return;

    int middle = (low + high) / 2;

    mergeSort(list, low, middle, sortBy);
    mergeSort(list, middle + 1, high, sortBy);
    mergeHalves(list, low, middle, high, sortBy);
}

// Sorting a copy keeps the positions stored in the hash table correct
int copyAndSortBooks(Book sortedBooks[], int sortBy)
{
    for (int i = 0; i < bookCount; i++)
        sortedBooks[i] = books[i];

    mergeSort(sortedBooks, 0, bookCount - 1, sortBy);
    return bookCount;
}

void displaySortedBooks(int sortBy)
{
    Book sortedBooks[MAX_BOOKS];
    copyAndSortBooks(sortedBooks, sortBy);

    for (int i = 0; i < bookCount; i++)
        printBook(sortedBooks[i]);
}


// ---------------------------------------------------------
//  Binary search (searchBy: 2 = title, 3 = author)
// ---------------------------------------------------------

string getSearchValue(Book book, int searchBy)
{
    if (searchBy == 2)
        return toLowerCase(book.title);

    return toLowerCase(book.author);
}

void binarySearch(string searchText, int searchBy)
{
    Book sortedBooks[MAX_BOOKS];
    copyAndSortBooks(sortedBooks, searchBy);

    searchText = toLowerCase(searchText);

    int low = 0;
    int high = bookCount - 1;
    int firstMatch = -1;

    while (low <= high)
    {
        int middle = (low + high) / 2;
        string value = getSearchValue(sortedBooks[middle], searchBy);

        if (value == searchText)
        {
            firstMatch = middle;
            high = middle - 1;
        }
        else if (value < searchText)
        {
            low = middle + 1;
        }
        else
        {
            high = middle - 1;
        }
    }

    if (firstMatch == -1)
    {
        cout << "Book not found.\n";
        return;
    }

    for (int i = firstMatch; i < bookCount; i++)
    {
        if (getSearchValue(sortedBooks[i], searchBy) != searchText)
            break;

        printBook(sortedBooks[i]);
    }
}


// ---------------------------------------------------------
//  Borrowing history (linked list)
// ---------------------------------------------------------

void addHistory(string action, int bookId, int userId)
{
    string record = action + " book=" + to_string(bookId) + " user=" + to_string(userId);
    HistoryNode* newNode = new HistoryNode{record, NULL};

    if (historyHead == NULL)
    {
        historyHead = newNode;
    }
    else
    {
        historyTail->next = newNode;
    }

    historyTail = newNode;
}

void showHistory()
{
    if (historyHead == NULL)
    {
        cout << "No history yet.\n";
        return;
    }

    for (HistoryNode* current = historyHead; current != NULL; current = current->next)
        cout << current->record << "\n";
}


// ---------------------------------------------------------
//  Waiting queue (FIFO)
// ---------------------------------------------------------

void enqueue(Book &book, int userId)
{
    for (QueueNode* current = book.queueFront; current != NULL; current = current->next)
    {
        if (current->userId == userId)
        {
            cout << "Already in queue.\n";
            return;
        }
    }

    QueueNode* newNode = new QueueNode{userId, NULL};

    if (book.queueFront == NULL)
    {
        book.queueFront = newNode;
    }
    else
    {
        book.queueRear->next = newNode;
    }

    book.queueRear = newNode;
    cout << "Book not available. Added to waiting queue.\n";
}

int dequeue(Book &book)
{
    QueueNode* firstNode = book.queueFront;
    int userId = firstNode->userId;

    book.queueFront = firstNode->next;

    if (book.queueFront == NULL)
        book.queueRear = NULL;

    delete firstNode;
    return userId;
}


// ---------------------------------------------------------
//  Borrow and return
// ---------------------------------------------------------

void borrowBook(int bookId, int userId)
{
    int index = findBookIndex(bookId);

    if (index == -1 || findUserIndex(userId) == -1)
    {
        cout << "Invalid book or user ID.\n";
        return;
    }

    if (books[index].borrowedBy == userId)
    {
        cout << "You already have this book.\n";
        return;
    }

    if (books[index].borrowedBy != 0)
    {
        enqueue(books[index], userId);
        return;
    }

    books[index].borrowedBy = userId;
    addHistory("BORROW", bookId, userId);
    cout << "Book issued.\n";
}

void returnBook(int bookId)
{
    int index = findBookIndex(bookId);

    if (index == -1 || books[index].borrowedBy == 0)
    {
        cout << "This book is not borrowed.\n";
        return;
    }

    addHistory("RETURN", bookId, books[index].borrowedBy);
    books[index].borrowedBy = 0;
    cout << "Book returned.\n";

    if (books[index].queueFront != NULL)
    {
        int nextUserId = dequeue(books[index]);
        borrowBook(bookId, nextUserId);
    }
}


// ---------------------------------------------------------
//  Category graph (BFS and DFS)
// ---------------------------------------------------------

void showGraph()
{
    for (int i = 0; i < CATEGORY_COUNT; i++)
    {
        cout << i << ". " << categoryNames[i] << " -> ";

        for (int j = 0; j < CATEGORY_COUNT; j++)
        {
            if (categoryGraph[i][j] == 1)
                cout << categoryNames[j] << "  ";
        }

        cout << "\n";
    }
}

void breadthFirstSearch(int startCategory)
{
    bool visited[CATEGORY_COUNT] = {false};
    int waiting[CATEGORY_COUNT];
    int front = 0;
    int rear = 0;

    waiting[rear++] = startCategory;
    visited[startCategory] = true;

    while (front < rear)
    {
        int current = waiting[front++];
        cout << categoryNames[current] << "  ";

        for (int next = 0; next < CATEGORY_COUNT; next++)
        {
            if (categoryGraph[current][next] == 1 && !visited[next])
            {
                visited[next] = true;
                waiting[rear++] = next;
            }
        }
    }

    cout << "\n";
}

void depthFirstSearch(int current, bool visited[])
{
    visited[current] = true;
    cout << categoryNames[current] << "  ";

    for (int next = 0; next < CATEGORY_COUNT; next++)
    {
        if (categoryGraph[current][next] == 1 && !visited[next])
            depthFirstSearch(next, visited);
    }
}


// ---------------------------------------------------------
//  Huffman coding
// ---------------------------------------------------------

HuffmanNode* removeSmallest(HuffmanNode* nodes[], int &nodeCount)
{
    int smallest = 0;

    for (int i = 1; i < nodeCount; i++)
    {
        if (nodes[i]->frequency < nodes[smallest]->frequency)
            smallest = i;
    }

    HuffmanNode* result = nodes[smallest];
    nodes[smallest] = nodes[nodeCount - 1];
    nodeCount--;

    return result;
}

void makeCodes(HuffmanNode* node, string code, string codes[])
{
    if (node->left == NULL && node->right == NULL)
    {
        codes[(unsigned char)node->character] = code;
        return;
    }

    makeCodes(node->left, code + "0", codes);
    makeCodes(node->right, code + "1", codes);
}

void deleteTree(HuffmanNode* node)
{
    if (node == NULL)
        return;

    deleteTree(node->left);
    deleteTree(node->right);
    delete node;
}

void compressHistory()
{
    string text;

    for (HistoryNode* current = historyHead; current != NULL; current = current->next)
        text += current->record + "\n";

    if (text.empty())
    {
        cout << "No history to compress.\n";
        return;
    }

    // Count how often each character appears
    int frequency[256] = {0};

    for (char letter : text)
        frequency[(unsigned char)letter]++;

    // Build the Huffman tree
    HuffmanNode* nodes[256];
    int nodeCount = 0;

    for (int i = 0; i < 256; i++)
    {
        if (frequency[i] > 0)
            nodes[nodeCount++] = new HuffmanNode{(char)i, frequency[i], NULL, NULL};
    }

    while (nodeCount > 1)
    {
        HuffmanNode* first = removeSmallest(nodes, nodeCount);
        HuffmanNode* second = removeSmallest(nodes, nodeCount);

        nodes[nodeCount++] = new HuffmanNode{0, first->frequency + second->frequency, first, second};
    }

    HuffmanNode* root = nodes[0];

    // Replace every character with its code
    string codes[256];
    string bits;

    makeCodes(root, "", codes);

    for (char letter : text)
        bits += codes[(unsigned char)letter];

    // Save the bits to a file, 8 bits per byte
    ofstream file("history.huf", ios::binary);

    for (size_t start = 0; start < bits.length(); start += 8)
    {
        unsigned char byte = 0;

        for (size_t offset = 0; offset < 8; offset++)
        {
            bool bitIsOne = (start + offset < bits.length() && bits[start + offset] == '1');
            byte = byte * 2 + bitIsOne;
        }

        file.put(byte);
    }

    file.close();

    // Decode the bits to check that nothing was lost
    string decodedText;
    HuffmanNode* current = root;

    for (char bit : bits)
    {
        if (bit == '0')
            current = current->left;
        else
            current = current->right;

        if (current->left == NULL && current->right == NULL)
        {
            decodedText += current->character;
            current = root;
        }
    }

    cout << "Original size  : " << text.length() << " bytes\n";
    cout << "Compressed size: " << (bits.length() + 7) / 8 << " bytes (saved in history.huf)\n";
    cout << "Decoding check : " << (decodedText == text ? "Successful" : "Failed") << "\n";

    deleteTree(root);
}


// ---------------------------------------------------------
//  Complexity summary
// ---------------------------------------------------------

void showComplexity()
{
    cout << "n = books, u = users, w = waiting users, V = categories,\n"
         << "L = history text length, k = different characters\n\n"
         << "Add book               : O(1) average (duplicate check by hash)\n"
         << "Search by ID (hashing) : O(1) average, O(n) worst\n"
         << "Search title/author    : O(n log n) sort + O(log n) binary search\n"
         << "Merge sort             : O(n log n) time, O(n) space\n"
         << "Borrow / return        : O(u + w)\n"
         << "Dequeue / add history  : O(1)\n"
         << "BFS and DFS (matrix)   : O(V^2)\n"
         << "Huffman coding         : O(L + k^2) tree and counting, plus output bits\n";
}


// ---------------------------------------------------------
//  Sample data and main menu
// ---------------------------------------------------------

void loadSampleData()
{
    addBook(101, "C++ Primer",                 "Lippman", 2012, 0);
    addBook(102, "Data Structures in C++",     "Weiss",   2013, 1);
    addBook(103, "Introduction to Algorithms", "Cormen",  2009, 2);
    addBook(104, "Database System Concepts",   "Korth",   2019, 3);
    addBook(105, "Artificial Intelligence",    "Russell", 2020, 4);

    addUser(1, "Ali");
    addUser(2, "Sara");
    addUser(3, "Ahmed");

    categoryGraph[0][1] = 1;    // Programming     -> DataStructures
    categoryGraph[0][3] = 1;    // Programming     -> Database
    categoryGraph[1][2] = 1;    // DataStructures  -> Algorithms
    categoryGraph[2][4] = 1;    // Algorithms      -> AI
}

void showMenu()
{
    cout << "\n===== LIBRARY MENU =====\n"
         << " 1. Add book\n"
         << " 2. Add user\n"
         << " 3. Search by ID\n"
         << " 4. Search by title\n"
         << " 5. Search by author\n"
         << " 6. Display sorted books\n"
         << " 7. Borrow book\n"
         << " 8. Return book\n"
         << " 9. Borrowing history\n"
         << "10. Category graph (BFS / DFS)\n"
         << "11. Add category link\n"
         << "12. Compress history\n"
         << "13. Show complexity\n"
         << " 0. Exit\n";
}

int main()
{
    loadSampleData();

    while (true)
    {
        showMenu();
        int choice = readNumber("Choice: ");

        if (choice == 0)
        {
            break;
        }
        else if (choice == 1)
        {
            int id = readNumber("Book ID: ");
            string title = readText("Title: ");
            string author = readText("Author: ");
            int year = readNumber("Year: ");

            showGraph();
            int category = readNumber("Category number: ");

            if (category < CATEGORY_COUNT)
                addBook(id, title, author, year, category);
            else
                cout << "Invalid category.\n";
        }
        else if (choice == 2)
        {
            int id = readNumber("User ID: ");
            string name = readText("Name: ");
            addUser(id, name);
        }
        else if (choice == 3)
        {
            int index = findBookIndex(readNumber("Book ID: "));

            if (index == -1)
                cout << "Book not found.\n";
            else
                printBook(books[index]);
        }
        else if (choice == 4)
        {
            binarySearch(readText("Full title: "), 2);
        }
        else if (choice == 5)
        {
            binarySearch(readText("Author: "), 3);
        }
        else if (choice == 6)
        {
            int sortBy = readNumber("Sort by 1.Year 2.Title 3.Author: ");

            if (sortBy >= 1 && sortBy <= 3)
                displaySortedBooks(sortBy);
            else
                cout << "Invalid option.\n";
        }
        else if (choice == 7)
        {
            int bookId = readNumber("Book ID: ");
            int userId = readNumber("User ID: ");
            borrowBook(bookId, userId);
        }
        else if (choice == 8)
        {
            returnBook(readNumber("Book ID: "));
        }
        else if (choice == 9)
        {
            showHistory();
        }
        else if (choice == 10)
        {
            showGraph();
            int startCategory = readNumber("Start category number: ");

            if (startCategory >= CATEGORY_COUNT)
            {
                cout << "Invalid category.\n";
                continue;
            }

            cout << "BFS: ";
            breadthFirstSearch(startCategory);

            bool visited[CATEGORY_COUNT] = {false};
            cout << "DFS: ";
            depthFirstSearch(startCategory, visited);
            cout << "\n";
        }
        else if (choice == 11)
        {
            showGraph();
            int fromCategory = readNumber("Prerequisite category: ");
            int toCategory = readNumber("Next category: ");

            if (fromCategory < CATEGORY_COUNT && toCategory < CATEGORY_COUNT && fromCategory != toCategory)
                categoryGraph[fromCategory][toCategory] = 1;
            else
                cout << "Invalid link.\n";
        }
        else if (choice == 12)
        {
            compressHistory();
        }
        else if (choice == 13)
        {
            showComplexity();
        }
        else
        {
            cout << "Invalid choice.\n";
        }
    }

    return 0;
}
