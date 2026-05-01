

#ifndef SLOT_H
#define SLOT_H
#include <string>
namespace khairullin {
    template < class T >
    struct Slot {
        T value;
        std::string key;
        bool Tombstone;
        bool isEmpty;
        bool operator==(const Slot & x) const;
        void swap(Slot & other);

        Slot();
        ~Slot() = default;
        Slot(const T & value, const std::string & key);
        Slot & operator=(const Slot & slot);
    };
}

template< class T >
khairullin::Slot< T >::Slot():
value(),
key(""),
isEmpty(true),
Tombstone(false)
{}

template< class T >
khairullin::Slot< T >::Slot(const T & value, const std::string & key):
value(value),
key(key),
isEmpty(false),
Tombstone(false)
{}

template<class T>
khairullin::Slot<T> & khairullin::Slot<T>::operator=(const Slot & slot)
{
    auto temp(slot);
    swap(temp);
    return *this;
}

template< class T >
bool khairullin::Slot< T >::operator==(const Slot & x) const {
    return (value == x.value && isEmpty == x.isEmpty && Tombstone == x.Tombstone);
}

template< class T >
void khairullin::Slot< T >::swap(Slot & other) {
    std::swap(value, other.value);
    std::swap(key, other.key);
    std::swap(isEmpty, other.isEmpty);
    std::swap(Tombstone, other.Tombstone);
}
#endif
