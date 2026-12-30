#include "serving_mission/order_catalog.hpp"

#include <algorithm>
#include <utility>

namespace serving_mission
{

OrderCatalog::OrderCatalog(std::vector<std::string> items, std::vector<std::string> locations)
: items_(std::move(items)),
  locations_(std::move(locations))
{
}

bool OrderCatalog::contains(const Order & order) const
{
  const bool item_known = std::find(items_.begin(), items_.end(), order.item) != items_.end();
  const bool location_known =
    std::find(locations_.begin(), locations_.end(), order.location) != locations_.end();
  return item_known && location_known;
}

}  // namespace serving_mission
