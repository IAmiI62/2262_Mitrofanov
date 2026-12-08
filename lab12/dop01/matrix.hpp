#pragma once


class matrix {
private:
    int n;
    double** data;

    void clear() {
        if (data) {
            for (int i = 0; i < n; ++i)
                delete[] data[i];
            delete[] data;
            data = nullptr;
        }
        n = 0;
    }

public:
    matrix(int size = 0, double val = 0.0) {
        if (size < 0) throw std::invalid_argument("negative size");
        n = size;
        if (n == 0) {
            data = nullptr;
            return;
        }
        data = new double*[n];
        for (int i = 0; i < n; ++i) {
            data[i] = new double[n];
            for (int j = 0; j < n; ++j)
                data[i][j] = val;
        }
    }

    matrix(const matrix& other) {
        n = other.n;
        if (n == 0) {
            data = nullptr;
            return;
        }
        data = new double*[n];
        for (int i = 0; i < n; ++i) {
            data[i] = new double[n];
            for (int j = 0; j < n; ++j)
                data[i][j] = other.data[i][j];
        }
    }

    matrix& operator=(const matrix& other) {
        if (this == &other) return *this;
        clear();

        n = other.n;
        if (n == 0) {
            data = nullptr;
            return *this;
        }

        data = new double*[n];
        for (int i = 0; i < n; ++i) {
            data[i] = new double[n];
            for (int j = 0; j < n; ++j)
                data[i][j] = other.data[i][j];
        }
        return *this;
    }

    ~matrix() {
        clear();
    }

    int size() const { return n; }

    double* operator[](int i) { return data[i]; }
    const double* operator[](int i) const { return data[i]; }

    matrix operator+(const matrix& other) const {
        if (n != other.n)
            throw std::invalid_argument("size mismatch in operator+");

        matrix res(n);
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < n; ++j)
                res.data[i][j] = data[i][j] + other.data[i][j];
        return res;
    }

    matrix operator*(const matrix& other) const {
        if (n != other.n)
            throw std::invalid_argument("size mismatch in operator*");

        matrix res(n, 0.0);
        for (int i = 0; i < n; ++i)
            for (int k = 0; k < n; ++k)
                for (int j = 0; j < n; ++j)
                    res.data[i][j] += data[i][k] * other.data[k][j];
        return res;
    }

    matrix operator*(double k) const {
        matrix res(n);
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < n; ++j)
                res.data[i][j] = data[i][j] * k;
        return res;
    }

    friend matrix operator*(double k, const matrix& m) {
        return m * k;
    }

    double determinant() const {
        if (n == 0) return 1.0;

        matrix a(*this);
        double det = 1.0;
        const double eps = 1e-12;

        for (int col = 0; col < n; ++col) {
            int pivot = col;
            for (int row = col + 1; row < n; ++row)
                if (std::fabs(a.data[row][col]) > std::fabs(a.data[pivot][col]))
                    pivot = row;

            if (std::fabs(a.data[pivot][col]) < eps)
                return 0.0;

            if (pivot != col) {
                std::swap(a.data[pivot], a.data[col]);
                det = -det;
            }

            det *= a.data[col][col];

            for (int row = col + 1; row < n; ++row) {
                double factor = a.data[row][col] / a.data[col][col];
                for (int j = col; j < n; ++j)
                    a.data[row][j] -= factor * a.data[col][j];
            }
        }
        return det;
    }

    void print() const {
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < n; ++j)
                std::cout << std::setw(10) << data[i][j] << " ";
            std::cout << "\n";
        }
    }
};