/*
1. **Books**: Use `std::map<std::string, Book>` (ISBN -> Book details)
2. **Authors**: Use `std::unordered_set<std::string>` for unique author names
3. **Categories**: Use `std::set<std::string>` for book categories (auto-sorted)
4. **Checked Out**: Use `std::unordered_map<std::string, std::string>` (ISBN ->
borrower name)

implement functions:
- `addBook(isbn, title, author, category)`
- `checkOutBook(isbn, borrower)`
- `returnBook(isbn)`
- `findBooksByAuthor(author)` -> returns vector of books
- `listCategories()` -> shows all categories in alphabetical order
- `showCheckedOutBooks()` -> shows all currently borrowed books
*/

#include <iostream>
#include <map>
#include <set>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

struct Book {
  std::string isbn;
  std::string title;
  std::string author;
  std::string category;
};

class Library {
 private:
  std::map<std::string, Book> books;
  std::unordered_set<std::string> authors;
  std::set<std::string> categories;
  std::unordered_map<std::string, std::string> checkedOut;

 public:
  void addBook(const std::string& isbn, const std::string& title,
               const std::string& author, const std::string& category) {
    Book newBook{isbn, title, author, category};
    books[isbn] = newBook;
    authors.insert(author);
    categories.insert(category);
  }

  void checkOutBook(const std::string& isbn, const std::string& borrower) {
    if (books.find(isbn) != books.end()) {
      checkedOut[isbn] = borrower;
    } else {
      std::cout << "Book with ISBN " << isbn << " not found." << std::endl;
    }
  }

  void returnBook(const std::string& isbn) { checkedOut.erase(isbn); }

  std::vector<Book> findBooksByAuthor(const std::string& author) const {
    std::vector<Book> result;
    for (const auto& pair : books) {
      if (pair.second.author == author) {
        result.push_back(pair.second);
      }
    }
    return result;
  }

  void listCategories() const {
    std::cout << "Book Categories:" << std::endl;
    for (const auto& category : categories) {
      std::cout << category << std::endl;
    }
  }

  void showCheckedOutBooks() const {
    std::cout << "Checked Out Books:" << std::endl;
    for (const auto& pair : checkedOut) {
      const std::string& isbn = pair.first;
      const std::string& borrower = pair.second;
      const Book& book = books.at(isbn);
      std::cout << "ISBN: " << isbn << ", Title: " << book.title
                << ", Borrower: " << borrower << std::endl;
    }
  }
};

int main() {
  Library lib;
  lib.addBook("978-3-16-148410-0", "C++ Programming", "Bjarne Stroustrup",
              "Programming");
  lib.addBook("978-0-13-110362-7", "The C Programming Language",
              "Kernighan & Ritchie", "Programming");
  lib.addBook("978-0-201-83595-3", "Design Patterns", "Erich Gamma",
              "Software Engineering");

  lib.checkOutBook("978-3-16-148410-0", "Alice");
  lib.checkOutBook("978-0-13-110362-7", "Bob");

  lib.showCheckedOutBooks();

  std::cout << std::endl;
  lib.listCategories();

  std::cout << std::endl;
  auto booksByAuthor = lib.findBooksByAuthor("Bjarne Stroustrup");
  std::cout << "Books by Bjarne Stroustrup:" << std::endl;
  for (const auto& book : booksByAuthor) {
    std::cout << "ISBN: " << book.isbn << ", Title: " << book.title
              << std::endl;
  }

  return 0;
}
