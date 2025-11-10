#include <iostream>
#include <memory>
#include <string>
#include <vector>

class Document {
 private:
  std::string title;
  std::string content;

 public:
  Document(const std::string& t, const std::string& c) : title(t), content(c) {
    std::cout << "Document '" << title << "' created" << std::endl;
  }

  ~Document() {
    std::cout << "Document '" << title << "' destroyed" << std::endl;
  }

  const std::string& get_title() const { return title; }
  const std::string& get_content() const { return content; }
  void set_content(const std::string& new_content) { content = new_content; }
};

class Editor {
 private:
  std::string name;
  // TODO: Add shared_ptr to Document
  std::shared_ptr<Document> document;

 public:
  // TODO: Implement constructor
  Editor(const std::string& editor_name, std::shared_ptr<Document> doc) {
    name = editor_name;
    document = doc;
    std::cout << "Editor '" << name << "' opened document '";
  }

  // TODO: Implement destructor that announces editor closing
  ~Editor() {
    std::cout << "Editor '" << name << "' closed document '"
              << document->get_title() << "'" << std::endl;
  }

  // TODO: Implement edit method
  void edit(const std::string& new_content) {
    document->set_content(new_content);
    std::cout << "Editor '" << name << "' edited document '"
              << document->get_title() << "'" << std::endl;
  }

  // TODO: Implement method to show document info and reference count
  void show_info() const {
    std::cout << "Document Title: " << document->get_title() << std::endl;
    std::cout << "Document Content: " << document->get_content() << std::endl;
    std::cout << "Reference Count: " << document.use_count() << std::endl;
  }
};

class Viewer {
 private:
  std::string name;
  // TODO: Add shared_ptr to Document
  std::shared_ptr<Document> document;

 public:
  // TODO: Implement constructor
  Viewer(const std::string& viewer_name, std::shared_ptr<Document> doc) {
    name = viewer_name;
    document = doc;
    std::cout << "Viewer '" << name << "' opened document '"
              << document->get_title() << "'" << std::endl;
  }

  // TODO: Implement destructor that announces viewer closing
  ~Viewer() {
    std::cout << "Viewer '" << name << "' closed document '"
              << document->get_title() << "'" << std::endl;
  }

  // TODO: Implement view method
  void view() const {
    std::cout << "Viewer '" << name << "' is viewing document '"
              << document->get_title() << "': " << document->get_content()
              << std::endl;
  }

  // TODO: Implement method to show reference count
  void show_ref_count() const {
    std::cout << "Reference Count: " << document.use_count() << std::endl;
  }
};

int main() {
  auto document = std::make_shared<Document>("Report.txt", "Initial content");

  std::cout << "\nCreating editors and viewers...\n";
  {
    Editor editor1("Alice", document);
    Editor editor2("Bob", document);
    Viewer viewer1("Charlie", document);

    editor1.show_info();  // Should show ref count = 4 (document + 3 users)

    editor1.edit("Alice's changes");
    viewer1.view();

    {
      Viewer viewer2("Dave", document);
      viewer2.show_ref_count();  // Should show ref count = 5
    }
    std::cout << "Dave's viewer destroyed\n";

    editor2.show_info();  // Should show ref count = 4 again
  }
  std::cout << "All editors and viewers destroyed\n";

  std::cout << "Document ref count: " << document.use_count() << std::endl;

  return 0;
}
