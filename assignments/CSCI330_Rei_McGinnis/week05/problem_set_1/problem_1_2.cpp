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

struct Cat : Animal {
  void make_sound() const override { std::cout << "Meow!\n"; }
  ~Cat() override = default;
};

int main() {
  Animal* zoo[3] = {
      new Dog(), new Animal(), new Cat(),
      // Add a Cat class that meows
  };
  for (int i = 0; i < 3; i++) {
    zoo[i]->make_sound();
    delete zoo[i];
  }
  return 0;
}

// This tells me 'void' Dog::make_soud() const' marked 'override', but does not
// override and member function declared with 'override' does not override a
// base class member