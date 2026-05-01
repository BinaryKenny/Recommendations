//
// Created by Vadim Khairullin on 4/20/26.
//

#ifndef EQUAL_H
#define EQUAL_H
namespace khairullin {
    template< class T >
    struct Equal {
        bool operator()(const T & first, const T & second);
    };
}

template< class T >
bool khairullin::Equal< T >::operator()(const T & first, const T & second) {
    return first == second;
}
#endif
