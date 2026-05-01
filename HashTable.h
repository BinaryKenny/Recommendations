//
// Created by Vadim Khairullin on 4/20/26.
//

#ifndef HASHTABLE_H
#define HASHTABLE_H

#include "Equal.h"
#include "Hash.h"
#include "Slot.h"
#include "Vector.h"
namespace khairullin {
    template< class T, class Hash, class Equal >
    struct HashTable {
        Vector< Slot< T > > table;
        Equal equal;
        Hash hasher;

        HashTable();
        HashTable(size_t k);
        ~HashTable() = default;
        HashTable(Vector< Slot< T > > t, size_t k, size_t count);

        size_t find(const std::string & key);
        std::string find(const T & val);
        void write(const T & val, const std::string & key);
        void rehash(size_t new_size);
        bool remove(const T & val);
        bool remove(const std::string & key);
        void swap(HashTable & other);
        void show();
        size_t getSize() {
            return size;
        }
        size_t getCount() {
            return count;
        }
    private:
        size_t size = 11;
        size_t count = 0;
    };
}

template< class T, class Hash, class Equal >
khairullin::HashTable< T, Hash, Equal >::HashTable():
hasher(Hash()),
equal(Equal()),
table(Vector< Slot< T > >(11, Slot< T >()))
{}

template< class T, class Hash, class Equal >
khairullin::HashTable< T, Hash, Equal >::HashTable(size_t k):
size(k),
hasher(Hash()),
equal(Equal()),
table(Vector< Slot< T > >(k, Slot< T > ()))
{}

template< class T, class Hash, class Equal >
khairullin::HashTable< T, Hash, Equal >::HashTable(Vector< Slot< T > > t, size_t k, size_t count):
table(t),
size(k),
count(count),
equal(Equal()),
hasher(Hash())
{}

template<class T, class Hash, class Equal>
void khairullin::HashTable< T, Hash, Equal>::write(const T & val, const std::string & key) {
    if (count * 2 >= size) {
        rehash(size * 2);
    }
    Slot< T > slot(val, key);
    size_t index = hasher(val) % size;
    size_t homeSlot = index;
    size_t probe = 0;
    while (!table[index].isEmpty && !table[index].Tombstone) {
        probe++;
        index = (homeSlot + probe * probe) % size;
        if (homeSlot == index) {
            rehash(size * 2);
            return write(val);
        }
    }
    bool wasEmpty = table[index].isEmpty;
    table[index] = slot;
    if (wasEmpty) {
        count++;
    }
}

template< class T, class Hash, class Equal >
size_t khairullin::HashTable< T, Hash, Equal >::find(const std::string & key) {
    size_t index = hasher(key) % size;
    if (table[index].key == key) {
        return index;
    }
    size_t homeSlot = index;
    size_t probe = 1;
    index = homeSlot + probe;
    while (table[index] != key) {
        probe++;
        index = (homeSlot + probe * probe) % size;
        if (index == homeSlot) {
            throw std::logic_error("The element doesn't exist");
        }
    }
    return index;
}

template< class T, class Hash, class Equal >
std::string khairullin::HashTable< T, Hash, Equal >::find(const T & val) {
    std::string key = find(val);
    size_t index = hasher(key) % size;
    if (equal(table[index].value, val)) {
        return key;
    }
    size_t i = 1;
    size_t copy = (index + i * i) % size;
    while (!equal(table[copy].value, val)) {
        i++;
        copy = (index + i * i) % size;
        if (copy == index) {
            throw std::logic_error("The value wasn't found");
        }
    }
    return key;
}

template < class T, class Hash, class Equal >
void khairullin::HashTable<T, Hash, Equal >::rehash(size_t new_size) {
    HashTable new_table(new_size);
    size_t oldSize = size;
    for (size_t i = 0; i < oldSize; i++) {
        if (!table[i].isEmpty && !table[i].Tombstone) {
            new_table.write(table[i]);
        }
    }
    swap(new_table);
}

template< class T, class Hash, class Equal >
bool khairullin::HashTable< T, Hash, Equal >::remove(const std::string & key) {
    try {
        size_t index = find(key);
        table[index].Tombstone = true;
        return true;
    } catch (const std::logic_error & e) {
        return false;
    }
}

template<class T, class Hash, class Equal>
bool khairullin::HashTable<T, Hash, Equal>::remove(const T & val) {
    try {
        std::string key = find(val);
        return remove(key);
    } catch (const std::logic_error & e) {
        return false;
    }
}

template<class T, class Hash, class Equal>
void khairullin::HashTable<T, Hash, Equal>::swap(HashTable & other) {
    std::swap(table, other.table);
    std::swap(size, other.size);
    std::swap(count, other.count);
}

template<class T, class Hash, class Equal>
void khairullin::HashTable<T, Hash, Equal>::show() {
    for (size_t i = 0; i < size; i++) {
        if (!table[i].isEmpty && !table[i].Tombstone) {
            std::cout << table[i].value << " ";
        }
    }
}
#endif //HASHTABLE_H
