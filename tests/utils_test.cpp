#include <gtest/gtest.h>
#include "../include/utils.hpp"

TEST(GET_FIVE, RETURNS_FIVE) {
    EXPECT_EQ(getFive(), 5);
}