#pragma once
#include <iostream>
#include <vector>
#include <iomanip>

using namespace std;


template<typename T>
class Matrix2D {
private:
    size_t width;
    size_t height;
    T** data;

    // [0ptr][1ptr][2ptr][3ptr]    // [0ptr][ptr][ptr][ptr]    // [1ptr][ptr][ptr][ptr]    // [2ptr][ptr][ptr][ptr]     // [3ptr][ptr][ptr][ptr]

public:
    Matrix2D(size_t width, size_t height) : width{ width }, height{ height } {

        data = new T * [width];
        for (size_t x = 0; x < width; x++)
        {
            data[x] = new T[height];
        }

    }
    size_t getWidth() {
        return width;
    }
    size_t getHeight() {
        return height;
    }
    T* operator[](int x) {
        return data[x];
    }
    ~Matrix2D() {

        for (size_t x = 0; x < width; x++)
        {
            delete[] data[x];
        }
        delete[] data;
    }

    bool isValidIndex(int x, int y) {
        return (x >= 0 && x < width && y >= 0 && y < height);
    }

    bool isContains(T value) {
        for (size_t x = 0; x < width; x++) {
            for (size_t y = 0; y < height; y++) {
                if (data[x][y] == value) {
                    return true;
                }
            }
        }
        return false;
    }
};

class WayPoint {
public:
    int x;
    int y;
    int cost;
    WayPoint(int x, int y, int cost) : x{ x }, y{ y }, cost{ cost } {}
};


vector<WayPoint> getNextWayPoints(Matrix2D<int>& matrix, const WayPoint& current) {
    vector<WayPoint> next;
    // Move down
    if (matrix.isValidIndex(current.x, current.y + 1))
        next.emplace_back(current.x, current.y + 1, matrix[current.x][current.y + 1]);
    // Move right
    if (matrix.isValidIndex(current.x + 1, current.y))
        next.emplace_back(current.x + 1, current.y, matrix[current.x + 1][current.y]);
    return next;
}

void createAllPaths(Matrix2D<int>& matrix, WayPoint current,
    vector<WayPoint>& path,
    vector<vector<WayPoint>>& allPaths) {
    path.push_back(current);

    if (current.x == (int)matrix.getWidth() - 1 && current.y == (int)matrix.getHeight() - 1) {
        allPaths.push_back(path);
        path.pop_back();
        return;
    }

    auto nextPoints = getNextWayPoints(matrix, current);
    for (auto& next : nextPoints) {
        createAllPaths(matrix, next, path, allPaths);
    }

    path.pop_back(); // backtrack
}




