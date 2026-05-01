//
// Created by Vadim Khairullin on 4/30/26.
//

#ifndef FUNCTIONS_H
#define FUNCTIONS_H
#include "Vector.h"

namespace khairullin {
    template < class T>
    bool in(Vector< T > &v, const T & value) {
        for (size_t i = 0; i < v.getSize(); i++) {
            if (value == v[i]) {
                return true;
            }
        }
        return false;
    }
}
#endif //GRAPHS_FUNCTIONS_H
