#include <iostream>
#include <cstring>

class String {
protected:
    char* data;
    int length;

public:
    String() : length(0) {
        data = new char[1];
        data[0] = '\0';
    }

    String(const char* s) {
        if (s) {
            length = std::strlen(s);
            data = new char[length + 1];
            std::strcpy(data, s);
        } else {
            length = 0;
            data = new char[1];
            data[0] = '\0';
        }
    }

    String(const String& other) {
        length = other.length;
        data = new char[length + 1];
        std::strcpy(data, other.data);
    }

    String& operator=(const String& other) {
        if (this != &other) {
            delete[] data;
            length = other.length;
            data = new char[length + 1];
            std::strcpy(data, other.data);
        }
        return *this;
    }

    virtual ~String() {
        delete[] data;
    }

    int GetLength() const { return length; }

    void Clear() {
        delete[] data;
        length = 0;
        data = new char[1];
        data[0] = '\0';
    }

    String operator+(const String& other) const {
        char* temp = new char[length + other.length + 1];
        std::strcpy(temp, data);
        std::strcat(temp, other.data);
        String res(temp);
        delete[] temp;
        return res;
    }

    String& operator+=(const String& other) {
        char* temp = new char[length + other.length + 1];
        std::strcpy(temp, data);
        std::strcat(temp, other.data);
        delete[] data;
        data = temp;
        length += other.length;
        return *this;
    }

    bool operator==(const String& other) const {
        return std::strcmp(data, other.data) == 0;
    }

    bool operator!=(const String& other) const {
        return !(*this == other);
    }

    void Print() const { std::cout << data; }
};

class BitString : public String {
private:
    bool isValid(const char* s) const {
        if (!s) return false;
        for (int i = 0; s[i] != '\0'; ++i) {
            if (s[i] != '0' && s[i] != '1') return false;
        }
        return true;
    }

public:
    BitString() : String() {}

    BitString(const char* s) : String() {
        if (isValid(s)) {
            delete[] data;
            length = std::strlen(s);
            data = new char[length + 1];
            std::strcpy(data, s);
        } else {
            Clear(); 
        }
    }

    BitString(const BitString& other) : String(other) {}

    BitString& operator=(const BitString& other) {
        String::operator=(other);
        return *this;
    }

    ~BitString() override {}

    void ChangeSign() {
        if (length == 0) return;
        for (int i = 0; i < length; ++i) {
            data[i] = (data[i] == '0') ? '1' : '0';
        }
        for (int i = length - 1; i >= 0; --i) {
            if (data[i] == '0') {
                data[i] = '1';
                break;
            } else {
                data[i] = '0';
            }
        }
    }

    BitString operator+(const BitString& other) const {
        BitString res = *this;
        res += other;
        return res;
    }

    BitString& operator+=(const BitString& other) {
        String::operator+=(other);
        return *this;
    }
};

int main() {
    setlocale(LC_ALL, "Ukrainian");

    std::cout << "Тест String" << std::endl;
    String s1("Hello");
    String s2(" World");
    String s3 = s1 + s2;
    std::cout << "Конкатенація: "; s3.Print(); std::cout << std::endl;
    std::cout << "Довжина: " << s3.GetLength() << std::endl;

    std::cout << "\nТест BitString" << std::endl;
    
    BitString b1("1010");
    BitString b2("0011");
    
    std::cout << "Бітовий рядок 1: "; b1.Print(); std::cout << std::endl;
    
    b1.ChangeSign();
    std::cout << "Після зміни знака (додатковий код): "; b1.Print(); std::cout << std::endl;

    BitString b_invalid("10201"); 
    std::cout << "Спроба створити '10201' (має бути порожнім): "; 
    if (b_invalid.GetLength() == 0) std::cout << "[Порожньо]";
    else b_invalid.Print();
    std::cout << std::endl;

    BitString b4("1100");
    BitString b5("1100");
    std::cout << "Порівняння " << (b4 == b5 ? "Рівні" : "Не рівні") << std::endl;

    return 0;
}