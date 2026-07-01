#include <iostream>
#include <stdexcept>

class smart_array {
private:
    int* data;
    int capacity;
    int current_size;

public:
    smart_array(int size) {
        if (size <= 0) {
            throw std::invalid_argument("Size must be greater than zero.");
        }
        capacity = size;
        current_size = 0;
        data = new int[capacity];
    }

    ~smart_array() {
        delete[] data;
    }

    smart_array(const smart_array& other) {
        capacity = other.capacity;
        current_size = other.current_size;
        data = new int[capacity];
        for (int i = 0; i < current_size; ++i) {
            data[i] = other.data[i];
        }
    }

    smart_array& operator=(const smart_array& other) {
        if (this == &other) {
            return *this;
        }

        delete[] data;

        capacity = other.capacity;
        current_size = other.current_size;
        data = new int[capacity];

        for (int i = 0; i < current_size; ++i) {
            data[i] = other.data[i];
        }

        return *this;
    }

    void add_element(int value) {
        if (current_size >= capacity) {
            throw std::overflow_error("Array overflow!");
        }
        data[current_size] = value;
        current_size++;
    }

    int get_element(int index) const {
        if (index < 0 || index >= current_size) {
            throw std::out_of_range("Index out of range!");
        }
        return data[index];
    }
};

int main() {
    try {
        smart_array arr(5);
        arr.add_element(1);
        arr.add_element(4);
        arr.add_element(155);

        smart_array new_array(2);
        new_array.add_element(44);
        new_array.add_element(34);

        arr = new_array;

        std::cout << "Element at index 0: " << arr.get_element(0) << std::endl;
        std::cout << "Element at index 1: " << arr.get_element(1) << std::endl;
    }
    catch (const std::exception& ex) {
        std::cout << "Error: " << ex.what() << std::endl;
    }

    return 0;
}
