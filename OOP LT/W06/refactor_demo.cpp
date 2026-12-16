#include <cstddef>
#include <iostream>
#include <vector>

class IntStorage {
private:
    std::vector<int> data;

public:
    virtual ~IntStorage() = default;

    virtual void add(int value) {
        data.push_back(value);
    }

    virtual void addAll(const std::vector<int>& values) {
        for (int v : values) {
            add(v); // Self-use: goi ham ao add()
        }
    }

    std::size_t size() const { return data.size(); }
};

// --- THIET KE LOI: KE THUA ---
class CountingStorage : public IntStorage {
private:
    std::size_t addedCount{0};

public:
    void add(int value) override {
        ++addedCount;
        IntStorage::add(value);
    }

    void addAll(const std::vector<int>& values) override {
        addedCount += values.size();
        IntStorage::addAll(values); // Loi: lop cha goi lai add() -> dem gap doi!
    }

    std::size_t getAddedCount() const { return addedCount; }
};

// --- TAI CAU TRUC: COMPOSITION ---
class SafeCountingStorage {
private:
    IntStorage storage;
    std::size_t addedCount{0};

public:
    void add(int value) {
        ++addedCount;
        storage.add(value);
    }

    void addAll(const std::vector<int>& values) {
        addedCount += values.size();
        storage.addAll(values);
    }

    std::size_t size() const { return storage.size(); }
    std::size_t getAddedCount() const { return addedCount; }
};

int main() {
    std::cout << "Nguyen Duc Phat - 25120118\n";
    std::vector<int> batch{10, 20, 30};

    CountingStorage broken;
    broken.addAll(batch);
    std::cout << "[Inheritance] Actual size=" << broken.size()
              << ", Reported addedCount=" << broken.getAddedCount()
              << " (Expected: 3 -> FAILED)\n";

    SafeCountingStorage fixed;
    fixed.addAll(batch);
    std::cout << "[Composition] Actual size=" << fixed.size()
              << ", Reported addedCount=" << fixed.getAddedCount()
              << " (Expected: 3 -> PASSED)\n";

    return 0;
}