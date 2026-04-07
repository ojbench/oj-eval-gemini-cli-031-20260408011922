#ifndef PYLIST_H
#define PYLIST_H

#include <iostream>
#include <vector>
#include <memory>
#include <stdexcept>

class pylist;

struct ListData {
    std::vector<pylist> vec;
};

class pylist {
private:
    bool is_list;
    int int_val;
    std::shared_ptr<ListData> list_ptr;

    void print(std::ostream &os, std::vector<const ListData*> &visited) const {
        if (!is_list) {
            os << int_val;
        } else {
            for (auto ptr : visited) {
                if (ptr == list_ptr.get()) {
                    os << "[...]";
                    return;
                }
            }
            visited.push_back(list_ptr.get());
            os << "[";
            for (size_t i = 0; i < list_ptr->vec.size(); ++i) {
                if (i > 0) os << ", ";
                list_ptr->vec[i].print(os, visited);
            }
            os << "]";
            visited.pop_back();
        }
    }

public:
    pylist() {
        is_list = true;
        int_val = 0;
        list_ptr = std::make_shared<ListData>();
    }

    pylist(int v) {
        is_list = false;
        int_val = v;
        list_ptr = nullptr;
    }

    void append(const pylist &x) {
        if (is_list) {
            list_ptr->vec.push_back(x);
        } else {
            throw std::runtime_error("append to int");
        }
    }

    pylist pop() {
        if (is_list && !list_ptr->vec.empty()) {
            pylist back = list_ptr->vec.back();
            list_ptr->vec.pop_back();
            return back;
        }
        throw std::runtime_error("pop from empty list or int");
    }

    pylist &operator[](size_t i) {
        if (is_list) {
            return list_ptr->vec[i];
        }
        throw std::runtime_error("subscript int");
    }

    const pylist &operator[](size_t i) const {
        if (is_list) {
            return list_ptr->vec[i];
        }
        throw std::runtime_error("subscript int");
    }

    operator int() const {
        if (!is_list) {
            return int_val;
        }
        throw std::runtime_error("convert list to int");
    }

    friend std::ostream &operator<<(std::ostream &os, const pylist &ls) {
        std::vector<const ListData*> visited;
        ls.print(os, visited);
        return os;
    }
};

#endif //PYLIST_H
