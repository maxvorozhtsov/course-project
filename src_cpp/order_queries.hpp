#pragma once

#include "order_catalog.hpp"

#include <string_view>

namespace courier
{

    [[nodiscard]] const BaseOrder* FindOrder(const OrderCatalog<BaseOrder>& catalog, std::string_view deliveryAddress);
    [[nodiscard]] const BaseOrder* FindOrder(const OrderCatalog<BaseOrder>& catalog, BaseOrder::IdType orderId);

} // namespace courier
