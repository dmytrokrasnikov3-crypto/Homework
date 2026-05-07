#include <iostream>
#include <string>

class Pet {
protected:
    std::string name;        
    std::string type;
    double height;
    int age;
    double weight;

public:
    Pet(std::string n, std::string t, double h, int a, double w) 
        : name(n), type(t), height(h), age(a), weight(w) {}

    virtual void PrintInfo() const {
        std::cout << "Вид: " << type << " | Кличка: " << name << std::endl;
        std::cout << "Вік: " << age << " р. | Зріст: " << height << " см | Вага: " << weight << " кг" << std::endl;
    }

    virtual ~Pet() {} 
};

class Dog : public Pet {
private:
    std::string coatType;

public:
    Dog(std::string n, double h, int a, double w, std::string coat) 
        : Pet(n, "Собака", h, a, w), coatType(coat) {}

    void PrintInfo() const override {
        Pet::PrintInfo();
        std::cout << "Тип шерсті: " << coatType << std::endl;
    }
};

class Cat : public Pet {
private:
    std::string coatType;

public:
    Cat(std::string n, double h, int a, double w, std::string coat) 
        : Pet(n, "Кішка", h, a, w), coatType(coat) {}

    void PrintInfo() const override {
        Pet::PrintInfo();
        std::cout << "Тип шерсті: " << coatType << std::endl;
    }
};

class Parrot : public Pet {
private:
    std::string featherType;

public:
    Parrot(std::string n, double h, int a, double w, std::string feather) 
        : Pet(n, "Папуга", h, a, w), featherType(feather) {}

    void PrintInfo() const override {
        Pet::PrintInfo();
        std::cout << "Тип оперення: " << featherType << std::endl;
    }
};

int main() {
    setlocale(LC_ALL, "Ukrainian");

    Dog myDog("Барон", 60.5, 4, 25.0, "Жорстка коротка");
    Cat myCat("Сімба", 25.0, 2, 4.5, "Довга пухнаста");
    Parrot myParrot("Ріо", 15.2, 1, 0.3, "Яскраве гладке");

    std::cout << "======= БАЗА ДАНИХ ДОМАШНІХ ТВАРИН =======" << std::endl << std::endl;

    myDog.PrintInfo();
    std::cout << "-------------------------------------------" << std::endl;

    myCat.PrintInfo();
    std::cout << "-------------------------------------------" << std::endl;

    myParrot.PrintInfo();
    std::cout << "===========================================" << std::endl;

    return 0;
}