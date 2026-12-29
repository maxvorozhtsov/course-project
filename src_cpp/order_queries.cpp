#include "order_queries.hpp"

#include <algorithm>
#include <ranges>

namespace courier
{

    const BaseOrder* FindOrder(const OrderCatalog<BaseOrder>& catalog, std::string_view deliveryAddress)
    {
        const auto& orders = catalog.Items();
        const auto it = std::ranges::find_if(orders, [deliveryAddress](const auto& order) {
            return order->GetDeliveryAddress() == deliveryAddress;
        });
        return it != orders.end() ? it->get() : nullptr;
    }

    const BaseOrder* FindOrder(const OrderCatalog<BaseOrder>& catalog, BaseOrder::IdType orderId)
    {
        const auto& orders = catalog.Items();
        const auto it = std::ranges::find_if(orders, [orderId](const auto& order) {
            return order->GetOrderId() == orderId;
        });
        return it != orders.end() ? it->get() : nullptr;
    }

} // namespace courier
