#include <iostream>
#include <vector>
#include <iomanip>

#include "Matrix.h"

using namespace std;

//template<typename T>
//class Matrix2D {
//private:
//    size_t width, height;
//    vector<vector<T>> data;
//
//public:
//    Matrix2D(size_t w, size_t h) : width(w), height(h), data(w, vector<T>(h)) {}
//
//    size_t getWidth() const { return width; }
//    size_t getHeight() const { return height; }
//
//    vector<T>& operator[](int x) { return data[x]; }
//    const vector<T>& operator[](int x) const { return data[x]; }
//
//    bool isValidIndex(int x, int y) const {
//        return (x >= 0 && x < (int)width && y >= 0 && y < (int)height);
//    }
//};


int main() {
    srand(time(0));

    Matrix2D<int> matrix(5, 5);

    for (int x = 0; x < (int)matrix.getWidth(); x++) {
        for (int y = 0; y < (int)matrix.getHeight(); y++) {
            int randValue;
            do {
                randValue = rand() % (matrix.getHeight() * matrix.getWidth());
            } while (matrix.isContains(randValue));

            matrix[x][y] = randValue;
            cout << setw(3) << matrix[x][y];
        }
        cout << endl;
    }


    vector<WayPoint> path;
    vector<vector<WayPoint>> allPaths;

    createAllPaths(matrix, WayPoint(0, 0, matrix[0][0]), path, allPaths);

    cout << "Total paths found: " << allPaths.size() << "\n";
    for (size_t i = 0; i < allPaths.size(); ++i) {
        int sum = 0;
        cout << "Path " << i + 1 << ": ";
        for (auto& p : allPaths[i]) {
            cout << "(" << p.x << "," << p.y << ")=" << p.cost << " ";
            sum += p.cost;
        }
        cout << " | Sum = " << sum << "\n";
    }

    return 0;
}
