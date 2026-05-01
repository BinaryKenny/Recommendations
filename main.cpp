#include <iostream>
#include "Graph.hpp"

int main() {
    khairullin::Graph Friends;
    Friends.addNode();
    Friends.addWithConnection(0,1);
    size_t p = Friends.path(0,1);
    std::cout << Friends.Vertices << " " << p << "\n";
    std::string str = "World";
    khairullin::Hash hasher;
    size_t num = hasher(str);
    std::cout << num << std::endl;
}