#include <iostream>
#include <string>
#include <vector>

struct Node {
    std::string carNumber;
    std::vector<std::string> fines;
    Node* left;
    Node* right;

    Node(std::string number, std::string offense) 
        : carNumber(number), left(nullptr), right(nullptr) {
        fines.push_back(offense);
    }
};

class GAIDatabase {
private:
    Node* root;

    Node* insert(Node* node, std::string number, std::string offense) {
        if (node == nullptr) {
            return new Node(number, offense);
        }

        if (number == node->carNumber) {
            node->fines.push_back(offense);
        } else if (number < node->carNumber) {
            node->left = insert(node->left, number, offense);
        } else {
            node->right = insert(node->right, number, offense);
        }
        return node;
    }

    void printAll(Node* node) const {
        if (node != nullptr) {
            printAll(node->left);
            std::cout << "Номер: [" << node->carNumber << "]\nШтрафи:\n";
            for (const auto& fine : node->fines) {
                std::cout << " - " << fine << "\n";
            }
            std::cout << "---------------------------\n";
            printAll(node->right);
        }
    }

    void search(Node* node, std::string number) const {
        if (node == nullptr) {
            std::cout << "Дані за номером " << number << " відсутні.\n";
            return;
        }

        if (number == node->carNumber) {
            std::cout << "Знайдено номер " << number << ":\n";
            for (const auto& fine : node->fines) {
                std::cout << " - " << fine << "\n";
            }
        } else if (number < node->carNumber) {
            search(node->left, number);
        } else {
            search(node->right, number);
        }
    }

    void printRange(Node* node, std::string start, std::string end) const {
        if (node == nullptr) return;

        if (node->carNumber > start) {
            printRange(node->left, start, end);
        }

        if (node->carNumber >= start && node->carNumber <= end) {
            std::cout << "Машина: " << node->carNumber << " (К-сть штрафів: " << node->fines.size() << ")\n";
        }

        if (node->carNumber < end) {
            printRange(node->right, start, end);
        }
    }

public:
    GAIDatabase() : root(nullptr) {}

    void addViolation(std::string number, std::string offense) {
        root = insert(root, number, offense);
    }

    void printFullDatabase() const {
        if (!root) std::cout << "База порожня.\n";
        else printAll(root);
    }

    void printByNumber(std::string number) const {
        search(root, number);
    }

    void printByRange(std::string start, std::string end) const {
        std::cout << "Звіт за діапазоном від " << start << " до " << end << ":\n";
        printRange(root, start, end);
    }
};

int main() {
    setlocale(LC_ALL, "Ukrainian");
    GAIDatabase db;

    db.addViolation("AA1111BB", "Перевищення швидкості");
    db.addViolation("BC2222CB", "Паркування в недозволеному місці");
    db.addViolation("AA1111BB", "Проїзд на червоне світло");
    db.addViolation("AI5555II", "Керування без посвідчення");

    std::cout << "ПОВНА БАЗА ДАНИХ\n";
    db.printFullDatabase();

    std::cout << "\nПОШУК ЗА НОМЕРОМ AA1111BB\n";
    db.printByNumber("AA1111BB");

    std::cout << "\nДІАПАЗОН НОМЕРІВ (AA - AI)\n";
    db.printByRange("AA0000AA", "AI9999ZZ");

    return 0;
}