#include "order_queries.hpp"

namespace courier
{

    const BaseOrder* FindOrder(const OrderCatalog<BaseOrder>& catalog, std::string_view deliveryAddress)
    {
        for (const auto& order : catalog.Items())
        {
            if (order->GetDeliveryAddress() == deliveryAddress)
            {
                return order.get();
            }
        }
        return nullptr;
    }

    const BaseOrder* FindOrder(const OrderCatalog<BaseOrder>& catalog, BaseOrder::IdType orderId)
    {
        for (const auto& order : catalog.Items())
        {
            if (order->GetOrderId() == orderId)
            {
                return order.get();
            }
        }
        return nullptr;
    }

} // namespace courier
