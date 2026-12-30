#pragma once

#include <string>
#include <vector>

namespace serving_mission
{

struct Order
{
  std::string item;
  std::string location;
};

/// The items and locations this mission knows.
class OrderCatalog
{
public:
  OrderCatalog(std::vector<std::string> items, std::vector<std::string> locations);

  bool contains(const Order & order) const;

private:
  std::vector<std::string> items_;
  std::vector<std::string> locations_;
};

}  // namespace serving_mission
