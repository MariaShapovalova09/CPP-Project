#pragma once
#include "Errors.hpp"
#include <algorithm>
#include <memory>
#include <string>
#include <vector>

template<typename T>
class Repository {
    std::vector<std::unique_ptr<T>> items_;
    int nextId_ = 1;

public:
    int add(std::unique_ptr<T> item) {
        if (!item) throw PlannerError("пустой объект");

        if (item->id() == 0) {
            item->setId(nextId_);
            nextId_++;
        } else {
            if (find(item->id()) != nullptr) throw InputError("повторяется id " + std::to_string(item->id()));
            if (item->id() >= nextId_) nextId_ = item->id() + 1;
        }

        int id = item->id();
        items_.push_back(std::move(item));
        return id;
    }

    T* find(int id) const {
        for (const auto& item : items_) {
            if (item->id() == id) return item.get();
        }
        return nullptr;
    }

    T& get(int id) const {
        T* item = find(id);
        if (item == nullptr) throw FoundError("нет события с id " + std::to_string(id));
        return *item;
    }

    void remove(int id) {
        auto it = std::find_if(items_.begin(), items_.end(),
                               [id](const std::unique_ptr<T>& item) { return item->id() == id; });
        if (it == items_.end()) throw FoundError("нет события с id " + std::to_string(id));
        items_.erase(it);
    }

    std::vector<T*> all() const {
        std::vector<T*> result;
        for (const auto& item : items_) {
            result.push_back(item.get());
        }
        return result;
    }

    int size() const { return static_cast<int>(items_.size()); }

    void clear() {
        items_.clear();
        nextId_ = 1;
    }
};
