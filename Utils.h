#ifndef UTILS_H
#define UTILS_H
#include <vector>

using namespace std;

template <typename T>
int findIndex(const vector<T*>& items, int id) {
    int index = 0;

    for (T* item : items) {
        if (item != nullptr && item->getId() == id) {
            return index;
        }
        
        index++;
    }

    return -1; // if item wasn't found
} 

#endif // UTILS_H