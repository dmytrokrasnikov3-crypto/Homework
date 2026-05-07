#include <iostream>
#include <stdexcept>

template <typename T>
class Array {
private:
    struct Node {
        T data;
        Node* next;
        Node* prev;
        Node(T& value) : data(value), next(nullptr) {}
    };
    Node* head;
    Node* tail;
    int count;
    int capacity;
    int growStep;

    void deletNodes(Node* strtNode) {
        while (strtNode) {
            Node* temp = strtNode;
            strtNode = strtNode->next;
            delete temp;
        }
    }
public:
    Array(): head(nullptr), tail(nullptr), count(0), capacity(0), growStep(1) {}
    ~Array() {RemoveAll();}

    int GetSize() const { return capacity; }
    void SetSize(int size, int grow=1) {
        growStep = grow;
        if (size <count) {
            for (int i = count - 1; i >= size; --i) {
                RemoveAt(i);
            }
        } 
        capacity = size;  
    }

    int GetUpperBound() const { return count - 1; }
    bool IsEmpty() const { return count == 0; }
    void FreeExtra() {
        if (capacity > count) {
            capacity = count;
        }
    }
    void RemoveAll() {
        deletNodes(head);
        head = tail = nullptr;
        count = 0;
        capacity = 0;
    }

    T GetAt(int index) const {
        if (index < 0 || index >= count) throw std::out_of_range("Index out of range");
        Node* current = head;
        for (int i = 0; i < index; ++i) {
            current = current->next;
        }
        return current->data;
    }

    void SetAt(int index, T& value) {
        if (index < 0 || index >= count) throw std::out_of_range("Index out of range");
        Node* current = head;
        for (int i = 0; i < index; ++i) {
            current = current->next;
        }
        current->data = value;
    }

    T& operator[](int index) {
        if (index < 0 || index >= count) throw std::out_of_range("Index out of range");
        Node* current = head;
        for (int i = 0; i < index; ++i) {
            current = current->next;
        }
        return current->data;
    }

    void Add(T value) {
        if (count >= capacity) {
            SetSize(capacity + growStep);
        }
        Node* newNode = new Node(value);
        if (!head) {
            head = tail = newNode;
        } else {
            tail->next = newNode;
            newNode->prev = tail;
            tail = newNode;
        }
        count++;
    }

    void InsertAt(int index, T value) {
        if (index < 0 || index > count) throw std::out_of_range("Index out of range");
        if (count >= capacity) {
            SetSize(capacity + growStep);
        }
        Node* newNode = new Node(value);
        if (index == 0) {
            newNode->next = head;
            if (head) head->prev = newNode;
            head = newNode;
            if (!tail) tail = head;
        } else if (index == count) {
            tail->next = newNode;
            newNode->prev = tail;
            tail = newNode;
        } else {
            Node* current = head;
            for (int i = 0; i < index; ++i) {
                current = current->next;
            }
            newNode->next = current;
            newNode->prev = current->prev;
            current->prev->next = newNode;
            current->prev = newNode;
        }
        count++;
    }

    void RemoveAt(int index) {
        if (index < 0 || index >= count) throw std::out_of_range("Index out of range");
        Node* current = head;
        for (int i = 0; i < index; ++i) {
            current = current->next;
        }
        if (current->prev) {
            current->prev->next = current->next;
        } else {
            head = current->next;
        }
        if (current->next) {
            current->next->prev = current->prev;
        } else {
            tail = current->prev;
        }
        delete current;
        count--;
    }
};

int main() {
    try {
        Array<int> arr;
        arr.SetSize(2, 3);

        arr.Add(10);
        arr.Add(20);
        arr.Add(30);

        std::cout << "Елемент за індексом 2: " << arr[2] << std::endl;
        std::cout << "Поточний GetSize: " << arr.GetSize() << std::endl;
        std::cout << "GetUpperBound: " << arr.GetUpperBound() << std::endl;

        arr.RemoveAt(0);
        std::cout << "Після видалення індексу 0, новий індекс 0: " << arr[0] << std::endl;

    } catch (const std::exception& e) {
        std::cerr << "Помилка: " << e.what() << std::endl;
    }
    return 0;
}