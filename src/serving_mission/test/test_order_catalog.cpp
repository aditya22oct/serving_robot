#include <gtest/gtest.h>

#include "serving_mission/order_catalog.hpp"

using serving_mission::OrderCatalog;

class OrderCatalogTest : public ::testing::Test
{
protected:
  OrderCatalog catalog_{{"food", "beverage"}, {"table_1", "table_2"}};
};

TEST_F(OrderCatalogTest, ContainsKnownItemAndLocation)
{
  EXPECT_TRUE(catalog_.contains({"food", "table_2"}));
}

TEST_F(OrderCatalogTest, NeedsBothNamesToBeKnown)
{
  EXPECT_FALSE(catalog_.contains({"pizza", "table_1"}));
  EXPECT_FALSE(catalog_.contains({"food", "table_9"}));
  EXPECT_FALSE(catalog_.contains({"", ""}));
}

TEST_F(OrderCatalogTest, DoesNotMixUpItemsAndLocations)
{
  EXPECT_FALSE(catalog_.contains({"table_1", "food"}));
}
