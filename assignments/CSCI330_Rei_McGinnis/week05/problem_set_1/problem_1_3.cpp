#include <iostream>

struct Animal {
  virtual ~Animal() = default;
  virtual void make_sound() const {
    std::cout << "Some generic animal sound\n";
  }
};

struct Dog : Animal {
  void make_sound() const override { std::cout << "Woof!\n"; }
  ~Dog() override = default;
};

int main() {
  Animal* animal = new Dog();
  animal->make_sound();  // Should print "Woof!"
  delete animal;
  return 0;
}

// This tells me 'void' Dog::make_soud() const' marked 'override', but does not
// override and member function declared with 'override' does not override a
// base class member