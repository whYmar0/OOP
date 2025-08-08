#include <iostream>
#include <vector>
#include <string>
#include <stdexcept>
#include <memory>
#include <algorithm>

// Forward declarations
template<typename T>
class DataStorage;

class ExceptionLogger;

template<typename T>
class MemoryManager;

// ================================
// ExceptionLogger Class
// ================================
class ExceptionLogger {
private:
    std::vector<std::string> errorLog;

public:
    void logException(const std::exception& e) {
        errorLog.push_back(std::string("Exception: ") + e.what());
    }

    void printAll() const {
        std::cout << "=== Exception Log ===" << std::endl;
        for (const auto& error : errorLog) {
            std::cout << error << std::endl;
        }
        if (errorLog.empty()) {
            std::cout << "No exceptions logged." << std::endl;
        }
        std::cout << "===================" << std::endl;
    }

    void clear() {
        errorLog.clear();
    }

    // Stream output operator
    friend std::ostream& operator<<(std::ostream& os, const ExceptionLogger& logger) {
        os << "ExceptionLogger with " << logger.errorLog.size() << " errors:";
        for (const auto& error : logger.errorLog) {
            os << "\n  " << error;
        }
        return os;
    }
};

// ================================
// DataStorage Template Class
// ================================
template<typename T>
class DataStorage {
private:
    T* data;
    size_t capacity;
    size_t currentSize;

    void resize() {
        size_t newCapacity = capacity == 0 ? 1 : capacity * 2;
        T* newData = new T[newCapacity];
        
        try {
            for (size_t i = 0; i < currentSize; ++i) {
                newData[i] = data[i];
            }
        } catch (...) {
            delete[] newData;
            throw;
        }
        
        delete[] data;
        data = newData;
        capacity = newCapacity;
    }

public:
    // Iterator class
    class Iterator {
    private:
        T* ptr;
        const DataStorage<T>* container;
        size_t index;

    public:
        Iterator(T* p, const DataStorage<T>* cont, size_t idx) 
            : ptr(p), container(cont), index(idx) {}

        // Dereference operator
        T& operator*() {
            if (index >= container->currentSize) {
                throw std::out_of_range("Iterator out of range");
            }
            return *ptr;
        }

        // Pre-increment
        Iterator& operator++() {
            if (index >= container->currentSize) {
                throw std::out_of_range("Iterator increment out of range");
            }
            ++ptr;
            ++index;
            return *this;
        }

        // Pre-decrement
        Iterator& operator--() {
            if (index == 0) {
                throw std::out_of_range("Iterator decrement out of range");
            }
            --ptr;
            --index;
            return *this;
        }

        // Equality operators
        bool operator==(const Iterator& other) const {
            return ptr == other.ptr;
        }

        bool operator!=(const Iterator& other) const {
            return ptr != other.ptr;
        }
    };

    // Constructor
    DataStorage() : data(nullptr), capacity(0), currentSize(0) {}

    // Destructor
    ~DataStorage() {
        delete[] data;
    }

    // Copy constructor
    DataStorage(const DataStorage& other) : capacity(other.capacity), currentSize(other.currentSize) {
        data = new T[capacity];
        try {
            for (size_t i = 0; i < currentSize; ++i) {
                data[i] = other.data[i];
            }
        } catch (...) {
            delete[] data;
            throw;
        }
    }

    // Assignment operator
    DataStorage& operator=(const DataStorage& other) {
        if (this != &other) {
            T* newData = new T[other.capacity];
            try {
                for (size_t i = 0; i < other.currentSize; ++i) {
                    newData[i] = other.data[i];
                }
            } catch (...) {
                delete[] newData;
                throw;
            }
            
            delete[] data;
            data = newData;
            capacity = other.capacity;
            currentSize = other.currentSize;
        }
        return *this;
    }

    // Add element
    void add(const T& element) {
        try {
            if (currentSize >= capacity) {
                resize();
            }
            data[currentSize++] = element;
        } catch (const std::exception& e) {
            throw;
        }
    }

    // Get element
    T get(size_t index) const {
        try {
            if (index >= currentSize) {
                throw std::out_of_range("Index out of range in get()");
            }
            return data[index];
        } catch (const std::exception& e) {
            throw;
        }
    }

    // Remove element
    void remove(size_t index) {
        try {
            if (index >= currentSize) {
                throw std::out_of_range("Index out of range in remove()");
            }
            
            for (size_t i = index; i < currentSize - 1; ++i) {
                data[i] = data[i + 1];
            }
            --currentSize;
        } catch (const std::exception& e) {
            throw;
        }
    }

    // Size
    size_t size() const {
        return currentSize;
    }

    // Subscript operator
    T& operator[](size_t index) {
        if (index >= currentSize) {
            throw std::out_of_range("Index out of range in operator[]");
        }
        return data[index];
    }

    const T& operator[](size_t index) const {
        if (index >= currentSize) {
            throw std::out_of_range("Index out of range in operator[]");
        }
        return data[index];
    }

    // Iterator methods
    Iterator begin() {
        return Iterator(data, this, 0);
    }

    Iterator end() {
        return Iterator(data + currentSize, this, currentSize);
    }
};

// ================================
// Specialization for std::string
// ================================
template<>
class DataStorage<std::string> {
private:
    std::vector<std::string> data;

public:
    // Iterator class for string specialization
    class Iterator {
    private:
        std::vector<std::string>::iterator it;
        const DataStorage<std::string>* container;
        size_t index;

    public:
        Iterator(std::vector<std::string>::iterator i, const DataStorage<std::string>* cont, size_t idx) 
            : it(i), container(cont), index(idx) {}

        std::string& operator*() {
            if (index >= container->data.size()) {
                throw std::out_of_range("Iterator out of range");
            }
            return *it;
        }

        Iterator& operator++() {
            if (index >= container->data.size()) {
                throw std::out_of_range("Iterator increment out of range");
            }
            ++it;
            ++index;
            return *this;
        }

        Iterator& operator--() {
            if (index == 0) {
                throw std::out_of_range("Iterator decrement out of range");
            }
            --it;
            --index;
            return *this;
        }

        bool operator==(const Iterator& other) const {
            return it == other.it;
        }

        bool operator!=(const Iterator& other) const {
            return it != other.it;
        }
    };

    // Add string with validation
    void add(const std::string& str) {
        try {
            if (str.empty()) {
                throw std::invalid_argument("Cannot add empty string");
            }
            data.push_back(str);
        } catch (const std::exception& e) {
            throw;
        }
    }

    // Get string with processing
    std::string get(size_t index) const {
        try {
            if (index >= data.size()) {
                throw std::out_of_range("Index out of range in get()");
            }
            return data[index] + " (processed)";
        } catch (const std::exception& e) {
            throw;
        }
    }

    // Replace string
    void replace(size_t index, const std::string& newStr) {
        try {
            if (index >= data.size()) {
                throw std::out_of_range("Index out of range in replace()");
            }
            if (newStr.empty()) {
                throw std::invalid_argument("Cannot replace with empty string");
            }
            data[index] = newStr;
        } catch (const std::exception& e) {
            throw;
        }
    }

    // Remove element
    void remove(size_t index) {
        try {
            if (index >= data.size()) {
                throw std::out_of_range("Index out of range in remove()");
            }
            data.erase(data.begin() + index);
        } catch (const std::exception& e) {
            throw;
        }
    }

    // Size
    size_t size() const {
        return data.size();
    }

    // Subscript operators
    std::string& operator[](size_t index) {
        if (index >= data.size()) {
            throw std::out_of_range("Index out of range in operator[]");
        }
        return data[index];
    }

    const std::string& operator[](size_t index) const {
        if (index >= data.size()) {
            throw std::out_of_range("Index out of range in operator[]");
        }
        return data[index];
    }

    // Iterator methods
    Iterator begin() {
        return Iterator(data.begin(), this, 0);
    }

    Iterator end() {
        return Iterator(data.end(), this, data.size());
    }
};

// ================================
// MemoryManager Template Class
// ================================
template<typename T>
class MemoryManager {
private:
    std::vector<std::unique_ptr<DataStorage<T>>> containers;

public:
    // Allocate containers
    void allocate(size_t count) {
        try {
            containers.clear();
            for (size_t i = 0; i < count; ++i) {
                containers.push_back(std::make_unique<DataStorage<T>>());
            }
        } catch (const std::exception& e) {
            throw;
        }
    }

    // Deallocate all containers
    void deallocate() {
        containers.clear();
    }

    // Get container reference
    DataStorage<T>& getContainer(size_t index) {
        try {
            if (index >= containers.size()) {
                throw std::out_of_range("Container index out of range");
            }
            return *containers[index];
        } catch (const std::exception& e) {
            throw;
        }
    }

    // Get number of containers
    size_t getContainerCount() const {
        return containers.size();
    }
};

// ================================
// Main function with examples
// ================================
int main() {
    ExceptionLogger logger;

    std::cout << "=== Testing DataStorage<int> ===" << std::endl;
    try {
        DataStorage<int> numbers;
        numbers.add(10);
        numbers.add(20);
        numbers.add(30);
        
        std::cout << "Number at index 1: " << numbers.get(1) << std::endl;
        std::cout << "Size: " << numbers.size() << std::endl;
        
        // Test iterator
        std::cout << "All numbers: ";
        for (auto it = numbers.begin(); it != numbers.end(); ++it) {
            std::cout << *it << " ";
        }
        std::cout << std::endl;
        
        // Test std::for_each
        std::cout << "Using for_each: ";
        std::for_each(numbers.begin(), numbers.end(), [](const int& n) {
            std::cout << n << " ";
        });
        std::cout << std::endl;
        
        numbers.get(5); // This will throw an exception
    } catch (const std::exception& e) {
        logger.logException(e);
    }

    std::cout << "\n=== Testing DataStorage<std::string> ===" << std::endl;
    try {
        DataStorage<std::string> words;
        words.add("Hello");
        words.add("World");
        
        std::cout << "String at index 0: " << words.get(0) << std::endl;
        
        // Test replace
        words.replace(1, "Universe");
        std::cout << "After replacement: " << words.get(1) << std::endl;
        
        words.add(""); // This will throw an exception
    } catch (const std::exception& e) {
        logger.logException(e);
    }

    std::cout << "\n=== Testing MemoryManager ===" << std::endl;
    try {
        MemoryManager<int> manager;
        manager.allocate(3);
        
        manager.getContainer(0).add(100);
        manager.getContainer(1).add(200);
        manager.getContainer(2).add(300);
        
        std::cout << "Container 0, element 0: " << manager.getContainer(0).get(0) << std::endl;
        std::cout << "Container 1, element 0: " << manager.getContainer(1).get(0) << std::endl;
        std::cout << "Container 2, element 0: " << manager.getContainer(2).get(0) << std::endl;
        
        manager.getContainer(5); // This will throw an exception
    } catch (const std::exception& e) {
        logger.logException(e);
    }

    std::cout << "\n=== Exception Log ===" << std::endl;
    logger.printAll();
    
    std::cout << "\n=== Stream operator test ===" << std::endl;
    std::cout << logger << std::endl;

    return 0;
}
