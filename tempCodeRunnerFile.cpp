#include <iostream>
#include <vector>
#include <string>
using namespace std;

// Structure to store book details
struct Book {
    int id;
    string title;
    string author;
};

// Merge function for Merge Sort
void merge(vector<Book>& books, int left, int mid, int right) {
    int n1 = mid - left + 1;
    int n2 = right - mid;

    vector<Book> L(n1), R(n2);

    for (int i = 0; i < n1; i++)
        L[i] = books[left + i];
    for (int j = 0; j < n2; j++)
        R[j] = books[mid + 1 + j];

    int i = 0, j = 0, k = left;

    while (i < n1 && j < n2) {
        if (L[i].id <= R[j].id) {
            books[k++] = L[i++];
        } else {
            books[k++] = R[j++];
        }
    }

    while (i < n1)
        books[k++] = L[i++];

    while (j < n2)
        books[k++] = R[j++];
}

// Merge Sort function
void mergeSort(vector<Book>& books, int left, int right) {
    if (left < right) {
        int mid = left + (right - left) / 2;
        mergeSort(books, left, mid);
        mergeSort(books, mid + 1, right);
        merge(books, left, mid, right);
    }
}

// Binary Search function
int binarySearch(vector<Book>& books, int key) {
    int low = 0, high = books.size() - 1;

    while (low <= high) {
        int mid = low + (high - low) / 2;

        if (books[mid].id == key)
            return mid;
        else if (books[mid].id < key)
            low = mid + 1;
        else
            high = mid - 1;
    }
    return -1;
}

// Display books
void displayBooks(vector<Book>& books) {
    cout << "\nBook ID\tTitle\t\tAuthor\n";
    cout << "------------------------------------\n";
    for (auto& b : books) {
        cout << b.id << "\t" << b.title << "\t\t" << b.author << endl;
    }
}

int main() {
    vector<Book> books;
    int choice;

    do {
        cout << "\n--- Library Management System ---\n";
        cout << "1. Add Book\n";
        cout << "2. Display Books (Sorted by ID)\n";
        cout << "3. Search Book by ID\n";
        cout << "4. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        if (choice == 1) {
            Book b;
            cout << "Enter Book ID: ";
            cin >> b.id;
            cout << "Enter Title: ";
            cin.ignore();
            getline(cin, b.title);
            cout << "Enter Author: ";
            getline(cin, b.author);
            books.push_back(b);
            cout << "Book added successfully.\n";
        }

        else if (choice == 2) {
            if (books.empty()) {
                cout << "No books available.\n";
            } else {
                mergeSort(books, 0, books.size() - 1);
                displayBooks(books);
            }
        }

        else if (choice == 3) {
            if (books.empty()) {
                cout << "No books available to search.\n";
            } else {
                mergeSort(books, 0, books.size() - 1);
                int id;
                cout << "Enter Book ID to search: ";
                cin >> id;
                int index = binarySearch(books, id);

                if (index != -1) {
                    cout << "Book Found:\n";
                    cout << "ID: " << books[index].id << endl;
                    cout << "Title: " << books[index].title << endl;
                    cout << "Author: " << books[index].author << endl;
                } else {
                    cout << "Book not found.\n";
                }
            }
        }

        else if (choice == 4) {
            cout << "Exiting program.\n";
        }

        else {
            cout << "Invalid choice.\n";
        }

    } while (choice != 4);

    return 0;
}
