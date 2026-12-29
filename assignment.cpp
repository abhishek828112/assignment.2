#include <iostream>
#include <string>
using namespace std;

class LibraryBook {
private:
    int bookId;
    string bookTitle;
    string authorName;
    int numberOfCopies;
    float price;

    static int totalBookRecords;

public:
    LibraryBook() {
        bookId = 0;
        bookTitle = "Untitled";
        authorName = "Unknown";
        numberOfCopies = 0;
        price = 0.0f;
        totalBookRecords++;
    }

    LibraryBook(int id, string t, string a, int copies, float p) {
        bookId = id;
        bookTitle = t;
        authorName = a;
        numberOfCopies = copies;
        price = p;
        totalBookRecords++;
    }

    LibraryBook(const LibraryBook& other) {
        bookId = other.bookId;
        bookTitle = other.bookTitle;
        authorName = other.authorName;
        numberOfCopies = other.numberOfCopies;
        price = other.price;
        totalBookRecords++;
    }

    void inputDetails() {
        cout << "Enter Book ID: ";
        cin >> bookId;
        cout << "Enter book title: ";
        getline(cin >> ws, bookTitle);
        cout << "Enter author name: ";
        getline(cin, authorName);
        cout << "Enter number of copies: ";
        cin >> numberOfCopies;
        cout << "Enter price per copy: ";
        cin >> price;
    }

    void displayDetails() const;

    float getTotalValue() const {
        return numberOfCopies * price;
    }

    float* getPricePointer() {
        return &price;
    }

    int& getCopiesReference() {
        return numberOfCopies;
    }

    void displayTitleLength() const {
        cout << "Length of title \"" << bookTitle << "\": " << bookTitle.length() << " characters\n";
    }

    static int getTotalBookRecords() {
        return totalBookRecords;
    }
};

int LibraryBook::totalBookRecords = 0;

void LibraryBook::displayDetails() const {
    cout << "ID: " << bookId
         << " | Title: " << bookTitle
         << " | Author: " << authorName
         << " | Copies: " << numberOfCopies
         << " | Price: " << price << "\n";
}

void calculateLibraryValue(const LibraryBook books[], int size) {
    float grandTotal = 0.0f;
    for (int i = 0; i < size; i++) {
        grandTotal += books[i].getTotalValue();
    }
    cout << "\nTotal value of all books in the library: " << grandTotal << "\n";
}

void updateCopies(int& copiesRef, int newCount) {
    copiesRef = newCount;
}

int main() {
    const int SIZE = 3;

    LibraryBook library[SIZE];

    cout << "--- Enter Details for " << SIZE << " Books ---\n";
    for (int i = 0; i < SIZE; i++) {
        cout << "\nBook " << (i + 1) << ":\n";
        library[i].inputDetails();
    }

    cout << "\n--- Library Catalog ---\n";
    for (int i = 0; i < SIZE; i++) {
        cout << i + 1 << ". ";
        library[i].displayDetails();
    }

    calculateLibraryValue(library, SIZE);

    float* pricePtr = library[0].getPricePointer();
    cout << "\n[Pointer] Price of Book 1 accessed via pointer: " << *pricePtr << "\n";

    int newCopies;
    cout << "\nEnter updated number of copies for Book 2: ";
    cin >> newCopies;
    updateCopies(library[1].getCopiesReference(), newCopies);
    cout << "[Reference] Updated Book 2 details:\n";
    library[1].displayDetails();

    calculateLibraryValue(library, SIZE);

    LibraryBook paramBook(104, "The C++ Programming Language", "Bjarne Stroustrup", 2, 650.50f);
    cout << "\n[Parameterized Constructor] Created book:\n";
    paramBook.displayDetails();

    LibraryBook copiedBook(library[0]);
    cout << "\n[Copy Constructor] Copied from Book 1:\n";
    copiedBook.displayDetails();

    cout << "\n";
    library[0].displayTitleLength();

    cout << "\n[Static Member] Total LibraryBook objects created: " << LibraryBook::getTotalBookRecords() << "\n";

    return 0;
}