// lab2,1.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <iostream>
#include <iomanip>
#include <cmath>

using namespace std;

const double PI = 3.14159265358979323846;

class Vector {
private:
    double* data;
    int size;
public:
    Vector() : data(nullptr), size(0) {}

    Vector(int n) : size(n) {
        data = new double[size];
    }

    Vector(const Vector& other) : size(other.size) {
        data = new double[size];
        for (int i = 0; i < size; i++) {
            data[i] = other.data[i];
        }
    }

    ~Vector() {
        delete[] data;
    }

    Vector& operator=(const Vector& other) {
        if (this != &other) {
            delete[] data;
            size = other.size;
            data = new double[size];
            for (int i = 0; i < size; i++) {
                data[i] = other.data[i];
            }
        }
        return *this;
    }

    double& operator[](int index) {
        return data[index];
    }

    const double& operator[](int index) const {
        return data[index];
    }

    int getSize() const {
        return size;
    }

    Vector& operator++() {
        for (int i = 0; i < size; i++) {
            ++data[i];
        }
        return *this;
    }

    Vector operator++(int) {
        Vector temp(*this);
        for (int i = 0; i < size; i++) {
            data[i]++;
        }
        return temp;
    }

    Vector& operator--() {
        for (int i = 0; i < size; i++) {
            --data[i];
        }
        return *this;
    }

    Vector operator--(int) {
        Vector temp(*this);
        for (int i = 0; i < size; i++) {
            data[i]--;
        }
        return temp;
    }

    void init() {
        for (int i = 0; i < size; i++) {
            data[i] = i * sin(PI * i / 25.0);
        }
    }

    void print() const {
        for (int i = 0; i < size; i++) {
            cout << setw(10) << fixed << setprecision(4) << data[i];
        }
        cout << endl;
    }
};

class Matrix {
private:
    double** data;
    int rows;
    int cols;
public:
    Matrix() : data(nullptr), rows(0), cols(0) {}

    Matrix(int r, int c) : rows(r), cols(c) {
        data = new double* [rows];
        for (int i = 0; i < rows; i++) {
            data[i] = new double[cols];
        }
    }

    Matrix(const Matrix& other) : rows(other.rows), cols(other.cols) {
        data = new double* [rows];
        for (int i = 0; i < rows; i++) {
            data[i] = new double[cols];
            for (int j = 0; j < cols; j++) {
                data[i][j] = other.data[i][j];
            }
        }
    }

    ~Matrix() {
        for (int i = 0; i < rows; i++) {
            delete[] data[i];
        }
        delete[] data;
    }

    double at(int i, int j) const {
        return data[i][j];
    }

    void setAt(int i, int j, double val) {
        data[i][j] = val;
    }

    int getRows() const {
        return rows;
    }

    int getCols() const {
        return cols;
    }

    Matrix& operator++() {
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                ++data[i][j];
            }
        }
        return *this;
    }

    Matrix operator++(int) {
        Matrix temp(*this);
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                data[i][j]++;
            }
        }
        return temp;
    }

    Matrix& operator--() {
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                --data[i][j];
            }
        }
        return *this;
    }

    Matrix operator--(int) {
        Matrix temp(*this);
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                data[i][j]--;
            }
        }
        return temp;
    }

    void print() const {
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                cout << setw(10) << fixed << setprecision(4) << data[i][j];
            }
            cout << endl;
        }
    }

    static Matrix convert1Dto2D(const Vector& vec, int rows, int cols) {
        Matrix result(rows, cols);
        int vecIndex = 0;

        for (int i = 0; i < rows; i++) {
            double sum = 0.0;

            for (int j = 1; j < cols; j++) {
                if (vecIndex < vec.getSize()) {
                    sum += vec[vecIndex];
                    vecIndex++;
                }
            }

            vecIndex -= (cols - 1);

            for (int j = 0; j < cols; j++) {
                if (j == 0) {
                    result.setAt(i, j, sum);
                }
                else {
                    if (vecIndex < vec.getSize()) {
                        result.setAt(i, j, vec[vecIndex]);
                        vecIndex++;
                    }
                }
            }
        }

        return result;
    }
};

int main() {
    const int SIZE_1D = 25;
    const int ROWS_2D = 5;
    const int COLS_2D = 5;

    Vector vec1D(SIZE_1D);
    vec1D.init();

    cout << "Original 1D array:" << endl;
    vec1D.print();
    cout << endl;

    Matrix mat2D = Matrix::convert1Dto2D(vec1D, ROWS_2D, COLS_2D);

    cout << "Converted 2D array 5x5:" << endl;
    cout << "(first element in each row is sum of other four)" << endl;
    mat2D.print();
    cout << endl;

    cout << "Element at [2][3]: " << mat2D.at(2, 3) << endl;
    cout << "Set element [2][3] to 100.0" << endl;
    mat2D.setAt(2, 3, 100.0);
    cout << "Element at [2][3] after change: " << mat2D.at(2, 3) << endl;
    cout << endl;

    cout << "Vector element [10]: " << vec1D[10] << endl;
    vec1D[10] = 50.5;
    cout << "Vector element [10] after change: " << vec1D[10] << endl;

    return 0;
}
// Запуск программы: CTRL+F5 или меню "Отладка" > "Запуск без отладки"
// Отладка программы: F5 или меню "Отладка" > "Запустить отладку"

// Советы по началу работы 
//   1. В окне обозревателя решений можно добавлять файлы и управлять ими.
//   2. В окне Team Explorer можно подключиться к системе управления версиями.
//   3. В окне "Выходные данные" можно просматривать выходные данные сборки и другие сообщения.
//   4. В окне "Список ошибок" можно просматривать ошибки.
//   5. Последовательно выберите пункты меню "Проект" > "Добавить новый элемент", чтобы создать файлы кода, или "Проект" > "Добавить существующий элемент", чтобы добавить в проект существующие файлы кода.
//   6. Чтобы снова открыть этот проект позже, выберите пункты меню "Файл" > "Открыть" > "Проект" и выберите SLN-файл.
