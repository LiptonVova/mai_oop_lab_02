#include <gtest/gtest.h>
#include "../include/binary.hpp"


TEST(BinaryConstructor, DefaultConstructor) {
    Binary binary_test;

    ASSERT_EQ(binary_test.getArraySize(), 32);

    unsigned char* array = binary_test.getArray(); 
    for (size_t i = 0; i < 32; ++i) {
        ASSERT_EQ(array[i], '0');        
    }
}

TEST(BinaryConstructor, SizeValueConstructor) {
    const int n = 10;
    Binary binary_test(n, '1');

    ASSERT_EQ(binary_test.getArraySize(), 32);

    unsigned char* array = binary_test.getArray();
    for (size_t i = 0; i < n; ++i) {
        ASSERT_EQ(array[i], '1');
    }
    for (size_t i = n; i < 32; ++i) {
        ASSERT_EQ(array[i], '0');
    }
}

TEST(BinaryConstructor, StringConstructor) {
    const std::string str = "1001001010";
    const int size_str = str.size();
    Binary binary_test(str);

    ASSERT_EQ(binary_test.getArraySize(), 32);

    unsigned char* array = binary_test.getArray();
    for (size_t i = 0; i < size_str; ++i) {
        ASSERT_EQ(array[i], str[size_str - i - 1]);
    }

    for (size_t i = size_str; i < 32; ++i) {
        ASSERT_EQ(array[i], '0');
    }
}

TEST(BinaryConstructor, InitializerListConstructor) {
    Binary binary_test({'1', '0', '1', '0', '0'});
    const int size_list = 5;

    ASSERT_EQ(binary_test.getArraySize(), 32);

    unsigned char* array = binary_test.getArray();

    ASSERT_EQ(array[0], '0');
    ASSERT_EQ(array[1], '0');
    ASSERT_EQ(array[2], '1');
    ASSERT_EQ(array[3], '0');
    ASSERT_EQ(array[4], '1');
    
    for (size_t i = size_list; i < 32; ++i) {
        ASSERT_EQ(array[i], '0');
    }
}

TEST(BinaryConstructorFail, SizeValueConstructorInvalidSize) {
    ASSERT_THROW(Binary(33, '1'), std::logic_error);
}

TEST(BinaryConstructorFail, SizeValueConstructorInvalidChar) {
    ASSERT_THROW(Binary(5, '2'), std::logic_error);
}

TEST(BinaryConstructorFail, StringConstructorInvalidChar) {
    ASSERT_THROW(Binary("10201"), std::logic_error);
}

TEST(BinaryConstructorFail, InitializerListConstructorInvalidChar) {
    ASSERT_THROW(Binary({'1', '2', '0'}), std::logic_error);
}

TEST(BinaryCopy, CopyConstructor) {
    Binary original("1101");
    Binary copy(original);
        
    unsigned char* original_array = original.getArray();
    unsigned char* copy_array = copy.getArray();
    
    for (size_t i = 0; i < 32; ++i) {
        ASSERT_EQ(original_array[i], copy_array[i]);
    }
}

TEST(BinaryMove, MoveConstructor) {
    Binary original("1101");
    unsigned char* original_ptr = original.getArray();
    
    Binary moved(std::move(original));
    
    ASSERT_EQ(moved.getArray(), original_ptr);
    ASSERT_EQ(original.getArray(), nullptr);
    ASSERT_EQ(original.getArraySize(), 0);
}

TEST(BinaryCompare, EqualOperation) {
    Binary binary1("1101");
    Binary binary2("1101");
    Binary binary3("1100");
    
    ASSERT_TRUE(binary1.equal(binary2));
    ASSERT_FALSE(binary1.equal(binary3));
}

TEST(BinaryCompare, MoreOperation) {
    Binary binary1("1101"); 
    Binary binary2("1100");
    Binary binary3("1010");
    
    ASSERT_TRUE(binary1.more(binary2));
    ASSERT_TRUE(binary1.more(binary3));
    ASSERT_FALSE(binary2.more(binary1));
}

TEST(BinaryCompare, LessOperation) {
    Binary binary1("1010"); 
    Binary binary2("1100"); 
    Binary binary3("1101"); 
    
    ASSERT_TRUE(binary1.less(binary2));
    ASSERT_TRUE(binary1.less(binary3));
    ASSERT_FALSE(binary3.less(binary1));
}


TEST(BinaryOperations, Amount) {
    Binary binary_1("0010111");
    Binary binary_1_copy = binary_1;
    
    Binary binary_2("10111101");
    Binary binary_2_copy = binary_2;

    Binary binary_summa = binary_1.amount(binary_2);

    Binary expected("11010100");

    ASSERT_TRUE(binary_summa.equal(expected));
    ASSERT_TRUE(binary_1.equal(binary_1_copy)); // не изменились binary_1 и binary_2
    ASSERT_TRUE(binary_2.equal(binary_2_copy));
}

TEST(BinaryOperations, Subtraction) {
    Binary binary_1("101");
    Binary binary_1_copy = binary_1;
    
    Binary binary_2("011");
    Binary binary_2_copy = binary_2;

    Binary binary_summa = binary_1.subtraction(binary_2);

    Binary expected("10");

    ASSERT_TRUE(binary_summa.equal(expected));
    ASSERT_TRUE(binary_1.equal(binary_1_copy)); // не изменились binary_1 и binary_2
    ASSERT_TRUE(binary_2.equal(binary_2_copy));
}


TEST(BinaryOperations, AmountWithCarry) {
    Binary a("1");
    Binary b("1");
    Binary result = a.amount(b);
    Binary expected("10");
    
    ASSERT_TRUE(result.equal(expected));
}

TEST(BinaryOperations, AmountZero) {
    Binary a("1101");
    Binary b("0");
    Binary result = a.amount(b);
    
    ASSERT_TRUE(result.equal(a));
}

TEST(BinaryOperations, AmountOverflow) {
    Binary a(32, '1');
    Binary b("1");
    
    ASSERT_THROW(a.amount(b), std::logic_error);
}


TEST(BinaryOperations, SubtractionEqual) {
    Binary a("1101");
    Binary b("1101");
    Binary result = a.subtraction(b);
    Binary expected("0");
    
    ASSERT_TRUE(result.equal(expected));
}

TEST(BinaryOperations, SubtractionNegative) {
    Binary a("011");
    Binary b("101");
    
    ASSERT_THROW(a.subtraction(b), std::logic_error);
}

TEST(BinaryOperations, ComplexOperations) {
    Binary a("1101");
    Binary b("1011");
    Binary c("10");
    
    Binary sum = a.amount(b);
    Binary result = sum.subtraction(c);
    Binary expected("10110");
    
    ASSERT_TRUE(result.equal(expected));
}

int main(int argc, char** argv) {
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}