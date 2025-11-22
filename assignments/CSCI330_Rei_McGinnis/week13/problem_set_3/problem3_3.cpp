#include <iostream>
#include <map>
#include <set>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

struct Book {
  std::string title;
  std::string author;
  std::string category;
  bool isAvailable = true;
};

class Library {
 private:
  std::map<std::string, Book> books;
  std::unordered_set<std::string> authors;
  std::set<std::string> categories;
  std::unordered_map<std::string, std::string> borrowers;

 public:
  void addBook(std::string isbn, std::string title, std::string author,
               std::string category) {
    Book newBook;
    newBook.title = title;
    newBook.author = author;
    newBook.category = category;
    categories.insert(category);
    books.insert({isbn, newBook});
    authors.insert(author);
  }

  Book checkOutBook(std::string isbn, std::string borrower) {
    if (books.count(isbn)) {
      if (!books[isbn].isAvailable) {
        throw std::runtime_error("This book is currently not available.");
      }
      books[isbn].isAvailable = false;
      borrowers.insert({isbn, borrower});
      return books[isbn];
    }
    throw std::runtime_error("Book doesnt exist at this library.");
  }

  void returnBook(std::string isbn) {
    if (borrowers.count(isbn)) {
      borrowers.erase(isbn);
      books[isbn].isAvailable = true;
      return;
    }
    throw std::runtime_error("Book is not signed out.");
  }

  std::vector<Book> findBooksByAuthor(std::string author) {
    std::vector<Book> result;
    if (authors.find(author) != authors.end()) {
      for (const auto& pair : books) {
        if (pair.second.author == author) {
          result.push_back(pair.second);
        }
      }
      return result;
    }
    throw std::runtime_error("Author doesn't exist");
  }

  void listCategories() {
    std::cout << "The categories are: ";
    for (std::string category : categories) {
      std::cout << category << " ";
    }
    std::cout << std::endl;
  }

  void showCheckedOutBooks() {
    std::cout << "The checked out books are: ";
    for (const auto& pair : borrowers) {
      std::cout << books[pair.first].title << " ";
    }
    std::cout << std::endl;
  }
};