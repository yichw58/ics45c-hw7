// ------------------------- Your tests - student_gtests.cpp ----------------------------- //
// Your own GoogleTest suite for the Array of int in int_array.hpp. It is graded: the
// autograder runs it against a correct Array and against several with one bug each. A test is
// worth something only when it passes on the correct Array and fails on a broken one, so a
// test that always fails (or that tests nothing) earns nothing.
//
// Two examples are given. Add tests of your own for the constructors, the copy and move
// operations, operator[] in and out of range, fill, and length.
// --------------------------------------------------------------------------------------- //

#include <gtest/gtest.h>

#include "int_array.hpp"

#include <string>
#include <utility>

TEST(IntArrayTests, DefaultArrayIsEmpty) {
    const Array a;
    EXPECT_EQ(a.length(), 0);
}

TEST(IntArrayTests, SizedArrayReportsItsLength) {
    const Array a{5};
    EXPECT_EQ(a.length(), 5);
}

// ADD YOUR TESTS HERE:

#include <gtest/gtest.h>

#include <string>
#include <utility>

#include "int_array.hpp"

// 3. Fill all elements
TEST(IntArrayTests, FillAllElements) {
    Array a{5};
    a.fill(7);

    for (int i = 0; i < a.length(); ++i) {
        EXPECT_EQ(a[i], 7);
    }
}

// 4. Fill overwrites previous values
TEST(IntArrayTests, FillOverwrite) {
    Array a{3};
    a.fill(5);
    a.fill(9);

    EXPECT_EQ(a[0], 9);
    EXPECT_EQ(a[1], 9);
    EXPECT_EQ(a[2], 9);
}

// 5. First and last valid indices
TEST(IntArrayTests, SubscriptValidBoundaries) {
    Array a{3};

    a[0] = 10;
    a[1] = 20;
    a[2] = 30;

    EXPECT_EQ(a[0], 10);
    EXPECT_EQ(a[1], 20);
    EXPECT_EQ(a[2], 30);
}

// 6. Invalid indices
TEST(IntArrayTests, SubscriptOutOfBounds) {
    Array a{3};

    EXPECT_THROW(a[-1] = 5, std::string);
    EXPECT_THROW(a[3] = 5, std::string);
    EXPECT_THROW(a[10] = 5, std::string);
}

// 7. Const operator[]
TEST(IntArrayTests, ConstSubscript) {
    Array a{3};
    a.fill(4);

    const Array& b = a;

    EXPECT_EQ(b[0], 4);
    EXPECT_EQ(b[2], 4);
    EXPECT_THROW((void)b[-1], std::string);
    EXPECT_THROW((void)b[3], std::string);
}

// 8. Exception message
TEST(IntArrayTests, ExceptionMessage) {
    Array a{3};

    try {
        a[3] = 10;
        FAIL() << "Expected an exception";
    } catch (const std::string& message) {
        EXPECT_NE(
            message.find("Exception operator[](3) Out Of Range"),
            std::string::npos
        );
    }
}

// 9. Empty array
TEST(IntArrayTests, EmptyArrayBoundaries) {
    Array a{0};

    EXPECT_EQ(a.length(), 0);
    EXPECT_THROW(a[0] = 1, std::string);
    EXPECT_THROW(a[-1] = 1, std::string);
}

// 10. Single-element array
TEST(IntArrayTests, SingleElementArray) {
    Array a{1};
    a.fill(42);

    EXPECT_EQ(a.length(), 1);
    EXPECT_EQ(a[0], 42);
    EXPECT_THROW(a[1] = 5, std::string);
    EXPECT_THROW(a[-1] = 5, std::string);
}

// 11. Deep copy constructor
TEST(IntArrayTests, DeepCopyConstructor) {
    Array a{3};
    a.fill(5);

    Array b{a};
    b[0] = 100;

    EXPECT_EQ(a[0], 5);
    EXPECT_EQ(b[0], 100);
    EXPECT_EQ(b[1], 5);
    EXPECT_EQ(b.length(), 3);
}

// 12. Deep copy assignment
TEST(IntArrayTests, DeepCopyAssignment) {
    Array a{3};
    a.fill(8);

    Array b{5};
    b.fill(2);

    b = a;
    b[0] = 99;

    EXPECT_EQ(a[0], 8);
    EXPECT_EQ(b[0], 99);
    EXPECT_EQ(b[1], 8);
    EXPECT_EQ(b.length(), 3);
}

// 13. Self-assignment
TEST(IntArrayTests, SelfAssignment) {
    Array a{3};
    a.fill(6);

    a = a;

    EXPECT_EQ(a.length(), 3);
    EXPECT_EQ(a[0], 6);
    EXPECT_EQ(a[2], 6);
}

// 14. Move constructor
TEST(IntArrayTests, MoveConstructorWorks) {
    Array a{3};
    a.fill(7);

    Array b{std::move(a)};

    EXPECT_EQ(b.length(), 3);
    EXPECT_EQ(b[0], 7);
    EXPECT_EQ(b[2], 7);
}

// 15. Move assignment
TEST(IntArrayTests, MoveAssignmentWorks) {
    Array a{3};
    a.fill(9);

    Array b{5};
    b.fill(1);

    b = std::move(a);

    EXPECT_EQ(b.length(), 3);
    EXPECT_EQ(b[0], 9);
    EXPECT_EQ(b[2], 9);
}

// 16. Swap arrays of different lengths
TEST(IntArrayTests, SwapArrays) {
    Array a{2};
    a.fill(3);

    Array b{4};
    b.fill(8);

    using std::swap;
    swap(a, b);

    EXPECT_EQ(a.length(), 4);
    EXPECT_EQ(b.length(), 2);

    EXPECT_EQ(a[0], 8);
    EXPECT_EQ(a[3], 8);
    EXPECT_EQ(b[0], 3);
    EXPECT_EQ(b[1], 3);
}
