//
// Created by Vadim Khairullin on 4/29/26.
//

#ifndef GRAPH_HPP
#define GRAPH_HPP

#include "Vector.h"
#include "List.hpp"
#include "Queue.hpp"
#include "HashTable.h"

namespace khairullin {
    struct Graph {
        Vector< List< size_t > * > graph;
        HashTable< size_t, Hash, Equal< size_t > > Indexes;
        size_t Vertices = 0;

        Graph();

        size_t path(size_t start, size_t target);
        void addNode();
        void connect(size_t vertex, size_t yav);
        void addWithConnection(size_t vertex, size_t yav);
        void deleteNode(size_t vertex);
    };
}

khairullin::Graph::Graph():
graph(Vector< List< size_t > * >()),
Indexes(HashTable< size_t, Hash, Equal< size_t > >())
{}

void khairullin::Graph::addNode() {
    graph.pushBack(nullptr);
    Vertices++;
}

void khairullin::Graph::connect(size_t vertex, size_t yav) {
    if (vertex >= Vertices || yav >= Vertices) {
        throw std::out_of_range("This vertex doesn't exist");
    }
    if (!graph[vertex]) {
        graph[vertex] = new List< size_t > (yav, nullptr, nullptr);
    }
    if (!graph[yav]) {
        graph[yav] = new List< size_t > (vertex, nullptr, nullptr);
    }
    graph[vertex]->pushBack(yav, graph[vertex]);
    graph[yav]->pushBack(vertex, graph[yav]);
}

void khairullin::Graph::addWithConnection(size_t vertex, size_t yav) {
    addNode();
    connect(vertex, yav);
}

void khairullin::Graph::deleteNode(size_t vertex) {
    for (size_t i = 0; i < Vertices; i++) {
        if (i != vertex) {
            auto head = graph[i];
            while (head->next) {
                if (head->val == graph[vertex]->val) {
                    head->cut(head);
                    break;
                }
                head = head->next;
            }
        }
    }
    graph.erase(vertex);
}

size_t khairullin::Graph::path(size_t start, size_t target) {
    if (start >= Vertices || target >= Vertices) {
        return Vertices;
    }
    if (start == target) {
        return 0;
    }

    Vector< bool > visited(Vertices, false);
    visited[start] = true;
    Queue< size_t > queue;
    queue.push(start);
    Vector< size_t > distances(Vertices, 0);
    while (queue.notEmpty()) {
        size_t vertex = queue.drop();
        if (vertex == target) {
            return distances[vertex];
        }
        auto child = graph[vertex];
        while (child) {
            if (!visited[child->val]) {
                queue.push(child->val);
                visited[child->val] = true;
                distances[child->val] = distances[vertex] + 1;
            }
            child = child->next;
        }
    }
    return Vertices;
};
#endif //GRAPH_HPP
