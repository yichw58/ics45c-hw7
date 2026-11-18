#include <gtest/gtest.h>

#include <string>

#include "matrix.hpp"

#include <sstream>

using namespace std;

TEST(MatrixTests, RowsAndCols) {
    Matrix<int> mat{3, 2};
    EXPECT_EQ(mat.num_rows(), 3);
    EXPECT_EQ(mat.num_cols(), 2);

    Matrix<double> mat2{5, 1};
    EXPECT_EQ(mat2.num_rows(), 5);
    EXPECT_EQ(mat2.num_cols(), 1);

    Matrix<string> mat3;
    EXPECT_EQ(mat3.num_rows(), 0);
    EXPECT_EQ(mat3.num_cols(), 0);
}

TEST(MatrixTests, Subscript) {
    Matrix<int> mat{2, 3};

    mat[0][0] = 10;
    mat[1][2] = 20;

    EXPECT_EQ(mat[0][0], 10);
    EXPECT_EQ(mat[1][2], 20);
}

TEST(MatrixTests, OutOfBounds) {
    Matrix<int> mat{2, 3};

    EXPECT_THROW((void)mat[-1][0], string);
    EXPECT_THROW((void)mat[2][0], string);

    EXPECT_THROW((void)mat[0][-1], string);
    EXPECT_THROW((void)mat[0][3], string);
}

TEST(MatrixTests, Fill) {
    Matrix<string> mat{2, 3};
    mat.fill("hello");

    for (int i = 0; i < mat.num_rows(); ++i) {
        for (int j = 0; j < mat.num_cols(); ++j) {
            EXPECT_EQ(mat[i][j], "hello");
        }
    }
}

TEST(MatrixTests, FillWithFn) {
    Matrix<int> mat{2, 3};

    mat.fill_with_fn([](int i, int j) {
        return i * 10 + j;
    });

    EXPECT_EQ(mat[0][0], 0);
    EXPECT_EQ(mat[0][1], 1);
    EXPECT_EQ(mat[0][2], 2);

    EXPECT_EQ(mat[1][0], 10);
    EXPECT_EQ(mat[1][1], 11);
    EXPECT_EQ(mat[1][2], 12);
}

TEST(MatrixTests, FillWithFnOneByFour) {
    Matrix<int> mat{1, 4};

    mat.fill_with_fn([](int i, int j) {
        return i * 10 + j;
    });

    EXPECT_EQ(mat[0][0], 0);
    EXPECT_EQ(mat[0][1], 1);
    EXPECT_EQ(mat[0][2], 2);
    EXPECT_EQ(mat[0][3], 3);
}

TEST(MatrixTests, FillWithFnFourByOne) {
    Matrix<int> mat{4, 1};

    mat.fill_with_fn([](int i, int j) {
        return i * 10 + j;
    });

    EXPECT_EQ(mat[0][0], 0);
    EXPECT_EQ(mat[1][0], 10);
    EXPECT_EQ(mat[2][0], 20);
    EXPECT_EQ(mat[3][0], 30);
}

TEST(MatrixTests, CopyIsDeep) {
    Matrix<int> original{2, 2};

    original.fill_with_fn([](int i, int j) {
        return i * 10 + j;
    });

    Matrix<int> copy = original;

    copy[0][0] = 99;

    EXPECT_EQ(original[0][0], 0);
    EXPECT_EQ(copy[0][0], 99);

    EXPECT_EQ(original[1][1], 11);
    EXPECT_EQ(copy[1][1], 11);
}

TEST(MatrixTests, StreamRoundTrip) {
    Matrix<double> original{2, 2};

    original[0][0] = 1.25;
    original[0][1] = 2.50;
    original[1][0] = 3.75;
    original[1][1] = 4.00;

    stringstream stream;
    stream << original;

    Matrix<double> copy{2, 2};
    stream >> copy;

    EXPECT_DOUBLE_EQ(copy[0][0], 1.25);
    EXPECT_DOUBLE_EQ(copy[0][1], 2.50);
    EXPECT_DOUBLE_EQ(copy[1][0], 3.75);
    EXPECT_DOUBLE_EQ(copy[1][1], 4.00);
}