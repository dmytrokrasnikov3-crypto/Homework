#include <iostream>
#include <string>

template <typename T1, typename T2>
class base {
protected:
    T1 value1;
    T2 value2;
public:
    base(T1 v1, T2 v2) : value1(v1), value2(v2) {
        std::cout << "Виклик конструктора base" << std::endl;
    }
    
    virtual ~base() {
        std::cout << "Виклик деструктора base" << std::endl;
    }

    void showBase() const {
        std::cout << "Value1: " << value1 << ", Value2: " << value2 << std::endl;
    }
};

template <typename T1, typename T2, typename T3, typename T4>
class child : public base<T1, T2> {
protected:
    T3 value3;
    T4 value4;
public:
    child(T1 v1, T2 v2, T3 v3, T4 v4) : base<T1, T2>(v1, v2), value3(v3), value4(v4) {
        std::cout << "Виклик конструктора child" << std::endl;
    }

    ~child() override {
        std::cout << "Виклик деструктора child" << std::endl;
    }

    void showChild() const {
        this->showBase();
        std::cout << "Value3: " << value3 << ", Value4: " << value4 << std::endl;
    }
};

template <typename T1, typename T2, typename T3, typename T4, typename T5, typename T6>
class child2 : public child<T1, T2, T3, T4> {
protected:
    T5 value5;
    T6 value6;
public:
    child2(T1 v1, T2 v2, T3 v3, T4 v4, T5 v5, T6 v6) 
        : child<T1, T2, T3, T4>(v1, v2, v3, v4), value5(v5), value6(v6) {
        std::cout << "Виклик конструктора child2" << std::endl;
    }

    ~child2() override {
        std::cout << "Виклик деструктора child2" << std::endl;
    }

    void showAll() const {
        this->showChild();
        std::cout << "Value5: " << value5 << ", Value6: " << value6 << std::endl;
    }
};

int main() {
    setlocale(LC_ALL, "Ukrainian");

    std::cout << "Створення об'єкта child2 з різними типами" << std::endl;
    
    child2<int, double, char, std::string, bool, float> obj(
        10,      
        3.14,
        'A',
        "Hello",
        true,
        2.5f
    );

    std::cout << "\nВиведення даних об'єкта" << std::endl;
    obj.showAll();

    std::cout << "\nЗавершення програми (виклик деструкторів)" << std::endl;
    return 0;
}