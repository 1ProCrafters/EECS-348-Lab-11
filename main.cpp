#include <iostream>
#include <fstream>
#include <vector>
using namespace std;

class Matrix {
    private:
        std::vector<std::vector<int>> matrix;

    public:
        void print_matrix() {
            for (const auto& row : matrix) {
                for (int val : row) {
                    std::cout << val << " ";
                }
                std::cout << "\n";
            }

            std::cout << "\n";
        }

        void main_diagonal_sum(Matrix m) {
            std::vector<std::vector<int>> matrix = m.get_matrix();
            int size = matrix.size();
            int result = 0;

            for (int i = 0; i < size; ++i) {
                result += matrix[i][i];
            }

            cout << "Main Diagonal Sum:\n";
            cout << result << endl;
        }

        void secondary_diagonal_sum(Matrix m) {
            std::vector<std::vector<int>> matrix = m.get_matrix();
            int size = matrix.size();
            int result = 0;

            for (int i = size; i > 0; --i) {
                result += matrix[i - 1][size - i];
            }

            cout << "Secondary Diagonal Sum:\n";
            cout << result << endl;
        }

        std::vector<std::vector<int>> get_matrix() {
            return matrix;
        }

        void set_matrix(const std::vector<std::vector<int>>& mat) {
            matrix = mat;
        }
    
    friend Matrix operator+(const Matrix& m1, const Matrix& m2);
    friend Matrix operator*(const Matrix& m1, const Matrix& m2);
};

Matrix operator+(const Matrix& m1, const Matrix& m2) {
    std::vector<std::vector<int>> matrix1 = m1.matrix;
    std::vector<std::vector<int>> matrix2 = m2.matrix;

    int size = matrix1.size();
    std::vector<std::vector<int>> result(size, std::vector<int>(0));

    for (int i = 0; i < size; ++i) {
        for (int j = 0; j < size; ++j) {
            result[i].push_back(matrix1[i][j] + matrix2[i][j]);
        }
    }
    
    Matrix result_matrix;
    result_matrix.set_matrix(result);

    cout << "Matrix Addition Result:\n";
    result_matrix.print_matrix();
    return result_matrix;
}

Matrix operator*(const Matrix& m1, const Matrix& m2) {
    std::vector<std::vector<int>> matrix1 = m1.matrix;
    std::vector<std::vector<int>> matrix2 = m2.matrix;
    int size = matrix1.size();
    std::vector<std::vector<int>> result(size, std::vector<int>(0));

    for (int i = 0; i < size; ++i) {
        for (int j = 0; j < size; ++j) {
            int sum = 0;
            for (int k = 0; k < size; ++k) {
                sum += matrix1[i][k] * matrix2[k][j];
            }
            result[i].push_back(sum);
        }
    }

    Matrix result_matrix;
    result_matrix.set_matrix(result);

    cout << "Matrix Multiplication Result:\n";
    result_matrix.print_matrix();
    return result_matrix;
}

void swap_rows(Matrix m, int row1=0, int row2=1) {
    std::vector<std::vector<int>> matrix = m.get_matrix();
    int size = matrix.size();
    if ((0 <= row1) == 1 && (row1 < size) == 1 && (0 <= row2) == 1 && (row2 < size) == 1) {
        std::vector<int> temp = matrix[row1];
        matrix[row1] = matrix[row2];
        matrix[row2] = temp;

        Matrix m2;
        m2.set_matrix(matrix);

        cout << "Swapped Rows:\n";
        m2.print_matrix();
    } else {
        cout << "Invalid row indices.\n";
    }
}

void swap_columns(Matrix m, int col1, int col2) {
    std::vector<std::vector<int>> matrix = m.get_matrix();
    int size = matrix.size();
    if ((0 <= col1) == 1 && (col1 < size) == 1 && (0 <= col2) == 1 && (col2 < size) == 1) {
        for (int i = 0; i < size; ++i) {
            std::swap(matrix[i][col1], matrix[i][col2]);
        }

        Matrix m2;
        m2.set_matrix(matrix);

        cout << "Swapped Columns:\n";
        m2.print_matrix();
    } else {
        cout << "Invalid column indices.\n";
    }
}

void update_matrix(Matrix m, int row=0, int col=0, int value=100) {
    std::vector<std::vector<int>> matrix = m.get_matrix();
    int size = matrix.size();
    if ((0 <= row) == 1 && (row < size) == 1 && (0 <= col) == 1 && (col < size) == 1) {
        matrix[row][col] = value;
    }

    m.set_matrix(matrix);

    cout << "Updated Matrix:\n";
    m.print_matrix();
}

std::vector<Matrix> read_matrices() {
    std::string fileName;
    cout << "Enter file name: " << endl;
    cin >> fileName;

    std::ifstream file(fileName);
    int size;
    file >> size;

    std::vector<std::vector<int>> matrix1(size, std::vector<int>(0));
    std::vector<std::vector<int>> matrix2(size, std::vector<int>(0));

    for (int i = 0; i < size; ++i) {
        for (int j = 0; j < size; ++j) {
            int element;
            file >> element;

            matrix1[i].push_back(element);
        }
    }

    for (int i = 0; i < size; ++i) {
        for (int j = 0; j < size; ++j) {
            int element;
            file >> element;

            matrix2[i].push_back(element);
        }
    }

    Matrix m1;
    m1.set_matrix(matrix1);
    Matrix m2;
    m2.set_matrix(matrix2);

    cout << "Loaded Matrices:\n";
    m1.print_matrix();
    m2.print_matrix();

    std::vector<Matrix> combined;
    combined.push_back(m1);
    combined.push_back(m2);

    return combined;
}

int main() {
    Matrix m1;
    Matrix m2;

    std::vector<Matrix> matrices = read_matrices();
    m1 = matrices[0];
    m2 = matrices[1];

    Matrix sum = m1 + m2;
    Matrix product = m1 * m2;

    m1.main_diagonal_sum(m1);
    m1.secondary_diagonal_sum(m1);
    
    swap_rows(m1, 2, 3);
    swap_columns(m1, 0, 1);
    update_matrix(m1);

    return 0;
}