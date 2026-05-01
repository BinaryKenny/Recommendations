//
// Created by Vadim Khairullin on 5/1/26.
//

#ifndef USERS_H
#define USERS_H

#include "Graph.hpp"

namespace khairullin {
    struct Users {
        Graph UserNet;

        void addUser(const std::string & name);
        void makeFriends(const std::string & nams1, const std::string & name2);
        void makeEnemy(const std::string & name1, const std::string & name2);
        bool deleteUser(const std::string & name);
        std::string getRecommendation(const std::string & name);
        Vector< std::string > seekPotentialFriends(const std::string & name);
        Vector< std::string > checkFriends(const std::string & name);
        size_t countOfFriends(const std::string & name);
    };
}

#endif
