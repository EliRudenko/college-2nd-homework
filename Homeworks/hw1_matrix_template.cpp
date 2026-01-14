#include <iostream>
#include <cstdlib>
#include <ctime>

using namespace std;

// Простой класс Point для использования в матрице
class Point {
    int x;
    int y;
public:
    Point() : x(0), y(0) {}
    Point(int xValue, int yValue) : x(xValue), y(yValue) {}

    int GetX() const { return x; }
    int GetY() const { return y; }
    void SetX(int value) { x = value; }
    void SetY(int value) { y = value; }

    // Перегруженные операции для Point
    Point operator+(const Point& other) const {
        return Point(x + other.x, y + other.y);
    }

    Point operator-(const Point& other) const {
        return Point(x - other.x, y - other.y);
    }

    Point operator*(const Point& other) const {
        return Point(x * other.x, y * other.y);
    }

    Point operator/(const Point& other) const {
        return Point(x / other.x, y / other.y);
    }

    bool operator<(const Point& other) const {
        if (x != other.x) {
            return x < other.x;
        }
        return y < other.y;
    }

    bool operator>(const Point& other) const {
        if (x != other.x) {
            return x > other.x;
        }
        return y > other.y;
    }

    void Print() const {
        cout << "(" << x << ", " << y << ")";
    }
};

// Случайное значение для int
int RandomValue(int minValue, int maxValue) {
    return minValue + rand() % (maxValue - minValue + 1);
}

// Случайное значение для Point
Point RandomValuePoint(int minValue, int maxValue) {
    int x = minValue + rand() % (maxValue - minValue + 1);
    int y = minValue + rand() % (maxValue - minValue + 1);
    return Point(x, y);
}

// Шаблонный класс матрицы
template <typename T>
class Matrix {
    int rows;
    int cols;
    T* data;

    // Выделение памяти одним массивом
    void Allocate() {
        data = new T[rows * cols];
    }

    // Очистка памяти
    void Clear() {
        delete[] data;
        data = 0;
    }

    // Доступ по индексу
    T& At(int i, int j) {
        return data[i * cols + j];
    }

    const T& At(int i, int j) const {
        return data[i * cols + j];
    }
public:
    Matrix() : rows(0), cols(0), data(0) {}

    Matrix(int r, int c) : rows(r), cols(c), data(0) {
        Allocate();
    }

    Matrix(const Matrix& other) : rows(other.rows), cols(other.cols), data(0) {
        Allocate();
        for (int i = 0; i < rows; ++i) {
            for (int j = 0; j < cols; ++j) {
                At(i, j) = other.At(i, j);
            }
        }
    }

    Matrix& operator=(const Matrix& other) {
        if (this == &other) {
            return *this;
        }
        Clear();
        rows = other.rows;
        cols = other.cols;
        Allocate();
        for (int i = 0; i < rows; ++i) {
            for (int j = 0; j < cols; ++j) {
                At(i, j) = other.At(i, j);
            }
        }
        return *this;
    }

    ~Matrix() {
        Clear();
    }

    // Ввод с клавиатуры
    void Input() {
        for (int i = 0; i < rows; ++i) {
            for (int j = 0; j < cols; ++j) {
                cout << "Element [" << i << "][" << j << "]: ";
                cin >> At(i, j);
            }
        }
    }

    // Заполнение случайными значениями
    void FillRandom(int minValue, int maxValue) {
        for (int i = 0; i < rows; ++i) {
            for (int j = 0; j < cols; ++j) {
                At(i, j) = RandomValue(minValue, maxValue);
            }
        }
    }

    // Печать матрицы
    void Print() const {
        for (int i = 0; i < rows; ++i) {
            for (int j = 0; j < cols; ++j) {
                PrintValue(At(i, j));
                cout << " ";
            }
            cout << endl;
        }
    }

    // Минимальный элемент
    T MinElement() const {
        T minValue = At(0, 0);
        for (int i = 0; i < rows; ++i) {
            for (int j = 0; j < cols; ++j) {
                if (At(i, j) < minValue) {
                    minValue = At(i, j);
                }
            }
        }
        return minValue;
    }

    // Максимальный элемент
    T MaxElement() const {
        T maxValue = At(0, 0);
        for (int i = 0; i < rows; ++i) {
            for (int j = 0; j < cols; ++j) {
                if (At(i, j) > maxValue) {
                    maxValue = At(i, j);
                }
            }
        }
        return maxValue;
    }

    // Поэлементные операции
    Matrix operator+(const Matrix& other) const {
        Matrix result(rows, cols);
        for (int i = 0; i < rows; ++i) {
            for (int j = 0; j < cols; ++j) {
                result.At(i, j) = At(i, j) + other.At(i, j);
            }
        }
        return result;
    }

    Matrix operator-(const Matrix& other) const {
        Matrix result(rows, cols);
        for (int i = 0; i < rows; ++i) {
            for (int j = 0; j < cols; ++j) {
                result.At(i, j) = At(i, j) - other.At(i, j);
            }
        }
        return result;
    }

    Matrix operator*(const Matrix& other) const {
        Matrix result(rows, cols);
        for (int i = 0; i < rows; ++i) {
            for (int j = 0; j < cols; ++j) {
                result.At(i, j) = At(i, j) * other.At(i, j);
            }
        }
        return result;
    }

    Matrix operator/(const Matrix& other) const {
        Matrix result(rows, cols);
        for (int i = 0; i < rows; ++i) {
            for (int j = 0; j < cols; ++j) {
                result.At(i, j) = At(i, j) / other.At(i, j);
            }
        }
        return result;
    }

private:
    // Вывод для int
    void PrintValue(const int& value) const {
        cout << value;
    }

    // Вывод для Point
    void PrintValue(const Point& value) const {
        value.Print();
    }
};

// Отдельная перегрузка для матрицы Point
template <>
void Matrix<Point>::FillRandom(int minValue, int maxValue) {
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            At(i, j) = RandomValuePoint(minValue, maxValue);
        }
    }
}

int main() {
    srand((unsigned)time(0));

    // Матрицы int
    Matrix<int> a(2, 2);
    Matrix<int> b(2, 2);
    a.FillRandom(1, 9);
    b.FillRandom(1, 9);

    cout << "Matrix A:" << endl;
    a.Print();
    cout << "Matrix B:" << endl;
    b.Print();

    Matrix<int> sum = a + b;
    cout << "A + B:" << endl;
    sum.Print();

    cout << "Min in A: " << a.MinElement() << endl;
    cout << "Max in A: " << a.MaxElement() << endl;

    // Матрица Point
    Matrix<Point> points(2, 2);
    points.FillRandom(1, 5);
    cout << "Point matrix:" << endl;
    points.Print();

    return 0;
}
