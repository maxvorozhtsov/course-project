#include "order_tracker.hpp"

#include "base_order.hpp"

#include <iostream>

namespace courier
{

    OrderTracker::OrderTracker(std::string_view name)
        : m_name{ name }
    {
    }

    void OrderTracker::Accept(const BaseOrder& order) const
    {
        std::cout << "[Трекер \"" << m_name << "\"] Принят заказ №" << order.GetOrderId()
            << " (" << order.GetOrderType() << "): " << order.Describe() << "\n";
    }

} // namespace courier
