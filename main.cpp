#include <bits/stdc++.h>
using namespace std;

class Matrix {
private:
    size_t n;
    vector<vector<int>> data;
public:
    // constructors
    Matrix() : n(0) {}
    Matrix(size_t n_) : n(n_), data(n_, vector<int>(n_, 0)) {}
    // access
    size_t size() const { return n; }
    int at(size_t r, size_t c) const { return data.at(r).at(c); }
    int& at(size_t r, size_t c) { return data.at(r).at(c); }

    // read matrix from stream (reads exactly n*n ints)
    void readFromStream(istream &is) {
        for (size_t i = 0; i < n; ++i) {
            for (size_t j = 0; j < n; ++j) {
                if (!(is >> data[i][j])) {
                    throw runtime_error("Unexpected EOF or bad data while reading matrix.");
                }
            }
        }
    }

    // set size and reserve storage
    void setSize(size_t n_) {
        n = n_;
        data.assign(n, vector<int>(n, 0));
    }

    // printing with aligned columns (setw chosen by maximum width of entries)
    string toString() const {
        if (n == 0) return "";
        int maxWidth = 1;
        for (size_t i = 0; i < n; ++i) for (size_t j = 0; j < n; ++j) {
            int val = data[i][j];
            int w = to_string(val).length();
            if (val < 0) ++w; // sign accounted in to_string anyway
            maxWidth = max(maxWidth, w);
        }
        ostringstream oss;
        for (size_t i = 0; i < n; ++i) {
            for (size_t j = 0; j < n; ++j) {
                oss << setw(maxWidth + 1) << data[i][j];
            }
            if (i + 1 < n) oss << '\n';
        }
        return oss.str();
    }

    friend ostream& operator<<(ostream &os, const Matrix &m) {
        os << m.toString();
        return os;
    }

    // operator+ (matrix addition)
    Matrix operator+(const Matrix &other) const {
        if (n != other.n) throw runtime_error("Matrix sizes do not match for addition.");
        Matrix result(n);
        for (size_t i = 0; i < n; ++i)
            for (size_t j = 0; j < n; ++j)
                result.data[i][j] = this->data[i][j] + other.data[i][j];
        return result;
    }

    // operator* (matrix multiplication)
    Matrix operator*(const Matrix &other) const {
        if (n != other.n) throw runtime_error("Matrix sizes do not match for multiplication.");
        Matrix result(n);
        for (size_t i = 0; i < n; ++i) {
            for (size_t j = 0; j < n; ++j) {
                long long sum = 0;
                for (size_t k = 0; k < n; ++k) {
                    sum += static_cast<long long>(data[i][k]) * other.data[k][j];
                }
                result.data[i][j] = static_cast<int>(sum);
            }
        }
        return result;
    }

    // sum of main and secondary diagonals (if center element counted twice when n is odd, it will be counted twice per instructions here)
    pair<long long,long long> sumDiagonals() const {
        long long mainDiag = 0, secDiag = 0;
        for (size_t i = 0; i < n; ++i) {
            mainDiag += data[i][i];
            secDiag  += data[i][n - 1 - i];
        }
        return {mainDiag, secDiag};
    }
};

// Practice 5: swap rows - pass by value so original isn't changed
Matrix swapRows(Matrix mat, size_t r1 = 0, size_t r2 = 1) {
    if (mat.size() == 0) return mat;
    size_t n = mat.size();
    if (r1 >= n || r2 >= n) {
        cout << "swapRows: invalid indices (" << r1 << ", " << r2 << "). No swap performed.\n";
        return mat;
    }
    for (size_t j = 0; j < n; ++j) {
        swap(mat.at(r1, j), mat.at(r2, j));
    }
    return mat;
}

// Practice 6: swap columns - pass by value
Matrix swapCols(Matrix mat, size_t c1 = 0, size_t c2 = 1) {
    if (mat.size() == 0) return mat;
    size_t n = mat.size();
    if (c1 >= n || c2 >= n) {
        cout << "swapCols: invalid indices (" << c1 << ", " << c2 << "). No swap performed.\n";
        return mat;
    }
    for (size_t i = 0; i < n; ++i) {
        swap(mat.at(i, c1), mat.at(i, c2));
    }
    return mat;
}

// Practice 7: update element - pass by value, default row=0,col=0,val=100
Matrix updateElement(Matrix mat, size_t r = 0, size_t c = 0, int value = 100) {
    if (mat.size() == 0) return mat;
    size_t n = mat.size();
    if (r >= n || c >= n) {
        cout << "updateElement: invalid index (" << r << ", " << c << "). No update performed.\n";
        return mat;
    }
    mat.at(r, c) = value;
    return mat;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cout << "Enter path to input file: ";
    string filename;
    if (!(cin >> filename)) {
        cerr << "No filename provided.\n";
        return 1;
    }

    ifstream ifs(filename);
    if (!ifs) {
        cerr << "Unable to open file: " << filename << '\n';
        return 1;
    }

    size_t N;
    if (!(ifs >> N)) {
        cerr << "Failed to read matrix size N from file.\n";
        return 1;
    }
    // initialize two matrices
    Matrix A, B;
    A.setSize(N); B.setSize(N);
    try {
        A.readFromStream(ifs);
        B.readFromStream(ifs);
    } catch (const exception &e) {
        cerr << "Error while reading matrices: " << e.what() << '\n';
        return 1;
    }

    cout << "\nMatrix A:\n" << A << "\n\n";
    cout << "Matrix B:\n" << B << "\n\n";

    // Addition
    try {
        Matrix sum = A + B;
        cout << "A + B =\n" << sum << "\n\n";
    } catch (const exception &e) {
        cout << "Addition error: " << e.what() << "\n\n";
    }

    // Multiplication
    try {
        Matrix prod = A * B;
        cout << "A * B =\n" << prod << "\n\n";
    } catch (const exception &e) {
        cout << "Multiplication error: " << e.what() << "\n\n";
    }

    // Diagonal sums (both matrices shown)
    {
        auto [mainA, secA] = A.sumDiagonals();
        cout << "Matrix A - main diagonal sum: " << mainA << ", secondary diagonal sum: " << secA << "\n";
        auto [mainB, secB] = B.sumDiagonals();
        cout << "Matrix B - main diagonal sum: " << mainB << ", secondary diagonal sum: " << secB << "\n\n";
    }

    // Swap rows (by value)
    {
        cout << "Swap rows 0 and 1 in A (function takes Matrix by value, original A unchanged):\n";
        Matrix swapped = swapRows(A, 0, 1);
        cout << swapped << "\n\n";
        cout << "Original A still:\n" << A << "\n\n";
    }

    // Swap columns (by value)
    {
        cout << "Swap columns 0 and 1 in B (function takes Matrix by value, original B unchanged):\n";
        Matrix swapped = swapCols(B, 0, 1);
        cout << swapped << "\n\n";
        cout << "Original B still:\n" << B << "\n\n";
    }

    // Update element (default and custom)
    {
        cout << "Update element at default (0,0) to 100 in A (pass-by-value):\n";
        Matrix updated = updateElement(A);
        cout << updated << "\n\n";

        cout << "Update element at (1,2) to 999 in B (pass-by-value):\n";
        Matrix updated2 = updateElement(B, 1, 2, 999);
        cout << updated2 << "\n\n";
    }

    cout << "Done.\n";
    return 0;
}
