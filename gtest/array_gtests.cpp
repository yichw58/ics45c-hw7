#include <gtest/gtest.h>

#include <string>

#include "array.hpp"

#include <sstream>
#include <utility>

using namespace std;

TEST(ArrayTests, Length) {
    Array<int> arr{3};
    EXPECT_EQ(arr.length(), 3);

    Array<string> arr2{10};
    EXPECT_EQ(arr2.length(), 10);

    EXPECT_EQ(Array<double>{}.length(), 0);
}

TEST(ArrayTests, FillWithFnInt) {
    Array<int> arr(4);

    arr.fill_with_fn([](int i) {
        return i * 2;
    });

    EXPECT_EQ(arr[0], 0);
    EXPECT_EQ(arr[1], 2);
    EXPECT_EQ(arr[2], 4);
    EXPECT_EQ(arr[3], 6);
}

TEST(ArrayTests, FillWithFnDouble) {
    Array<double> arr(3);

    arr.fill_with_fn([](int i) {
        return i * 0.5;
    });

    EXPECT_DOUBLE_EQ(arr[0], 0.0);
    EXPECT_DOUBLE_EQ(arr[1], 0.5);
    EXPECT_DOUBLE_EQ(arr[2], 1.0);
}


 // 4. Fill with strings
TEST(ArrayTests, FillString) {
    Array<string> arr{3};
    arr.fill("hello");

    EXPECT_EQ(arr[0], "hello");
    EXPECT_EQ(arr[1], "hello");
    EXPECT_EQ(arr[2], "hello");
}

// 5. Valid and invalid indices
TEST(ArrayTests, SubscriptBounds) {
    Array<int> arr{3};

    arr[0] = 10;
    arr[2] = 30;

    EXPECT_EQ(arr[0], 10);
    EXPECT_EQ(arr[2], 30);

    EXPECT_THROW(arr[-1] = 5, string);
    EXPECT_THROW(arr[3] = 5, string);
}

// 6. Const subscript
TEST(ArrayTests, ConstSubscript) {
    Array<double> arr{2};
    arr.fill(2.5);

    const Array<double>& c = arr;

    EXPECT_DOUBLE_EQ(c[0], 2.5);
    EXPECT_DOUBLE_EQ(c[1], 2.5);
    EXPECT_THROW((void)c[2], string);
}

// 7. Deep copy constructor
TEST(ArrayTests, CopyConstructorDeepCopy) {
    Array<string> a{2};
    a.fill("original");

    Array<string> b{a};
    b[0] = "modified";

    EXPECT_EQ(a[0], "original");
    EXPECT_EQ(b[0], "modified");
    EXPECT_EQ(b[1], "original");
}

// 8. Deep copy assignment
TEST(ArrayTests, CopyAssignmentDeepCopy) {
    Array<double> a{3};
    a.fill(1.5);

    Array<double> b{5};
    b.fill(9.0);

    b = a;
    b[0] = 7.5;

    EXPECT_EQ(b.length(), 3);
    EXPECT_DOUBLE_EQ(a[0], 1.5);
    EXPECT_DOUBLE_EQ(b[0], 7.5);
    EXPECT_DOUBLE_EQ(b[2], 1.5);
}

// 9. Self-assignment
TEST(ArrayTests, SelfAssignment) {
    Array<int> a{3};
    a.fill(6);

    a = a;

    EXPECT_EQ(a.length(), 3);
    EXPECT_EQ(a[0], 6);
    EXPECT_EQ(a[2], 6);
}

// 10. Move constructor
TEST(ArrayTests, MoveConstructor) {
    Array<string> a{3};
    a.fill("move");

    Array<string> b{std::move(a)};

    EXPECT_EQ(b.length(), 3);
    EXPECT_EQ(b[0], "move");
    EXPECT_EQ(b[2], "move");
    EXPECT_EQ(a.length(), 0);
}

// 11. Move assignment
TEST(ArrayTests, MoveAssignment) {
    Array<double> a{3};
    a.fill(4.5);

    Array<double> b{2};
    b.fill(1.0);

    b = std::move(a);

    EXPECT_EQ(b.length(), 3);
    EXPECT_DOUBLE_EQ(b[0], 4.5);
    EXPECT_DOUBLE_EQ(b[2], 4.5);
    EXPECT_EQ(a.length(), 0);
}

// 12. Swap
TEST(ArrayTests, SwapArrays) {
    Array<int> a{2};
    a.fill(3);

    Array<int> b{4};
    b.fill(8);

    using std::swap;
    swap(a, b);

    EXPECT_EQ(a.length(), 4);
    EXPECT_EQ(b.length(), 2);
    EXPECT_EQ(a[3], 8);
    EXPECT_EQ(b[1], 3);
}

// 13. Stream output formatting
TEST(ArrayTests, PrintFormat) {
    Array<int> a{2};
    a[0] = 3;
    a[1] = -2;

    std::ostringstream out;
    out << a;

    EXPECT_EQ(out.str(), "       3      -2");
}

// 14. Stream input and output round trip
TEST(ArrayTests, StreamRoundTrip) {
    Array<double> a{3};
    a[0] = 1.25;
    a[1] = 2.5;
    a[2] = 3.75;

    std::stringstream stream;
    stream << a;

    Array<double> b{3};
    stream >> b;

    EXPECT_DOUBLE_EQ(b[0], 1.25);
    EXPECT_DOUBLE_EQ(b[1], 2.5);
    EXPECT_DOUBLE_EQ(b[2], 3.75);
}

// 15. Lambda with capture
TEST(ArrayTests, FillWithFnCapture) {
    Array<int> a{4};
    int multiplier = 3;

    a.fill_with_fn([&](int i) {
        return i * multiplier;
    });

    EXPECT_EQ(a[0], 0);
    EXPECT_EQ(a[1], 3);
    EXPECT_EQ(a[2], 6);
    EXPECT_EQ(a[3], 9);
}

// 16. Other template types
TEST(ArrayTests, OtherTypes) {
    Array<char> chars{3};
    chars.fill('A');

    EXPECT_EQ(chars[0], 'A');
    EXPECT_EQ(chars[2], 'A');

    Array<bool> flags{2};
    flags.fill(true);

    EXPECT_TRUE(flags[0]);
    EXPECT_TRUE(flags[1]);

    Array<long long> numbers{2};
    numbers.fill(1234567890123LL);

    EXPECT_EQ(numbers[0], 1234567890123LL);
    EXPECT_EQ(numbers[1], 1234567890123LL);
}

// 17. Nested Array
TEST(ArrayTests, NestedArray) {
    Array<Array<int>> outer{2};

    outer[0] = Array<int>{3};
    outer[0].fill(5);

    outer[1] = outer[0];
    outer[1][0] = 99;

    EXPECT_EQ(outer[0][0], 5);
    EXPECT_EQ(outer[1][0], 99);
    EXPECT_EQ(outer[1][2], 5);
}

// 18. Empty and single-element arrays
TEST(ArrayTests, EmptyAndSingleElement) {
    Array<int> empty;

    EXPECT_EQ(empty.length(), 0);
    EXPECT_THROW((void)empty[0], string);

    Array<string> single{1};
    single.fill("only");

    EXPECT_EQ(single.length(), 1);
    EXPECT_EQ(single[0], "only");
    EXPECT_THROW((void)single[1], string);
}
