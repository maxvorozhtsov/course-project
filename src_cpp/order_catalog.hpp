#pragma once

#include "base_order.hpp"

#include <algorithm>
#include <concepts>
#include <cstddef>
#include <iterator>
#include <memory>
#include <numeric>
#include <ranges>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace courier
{

    template <typename T>
    requires std::derived_from<T, BaseOrder>
    class OrderCatalog
    {
    public:
        explicit OrderCatalog(std::string_view name)
            : m_name{ name }
        {
        }

        void Add(std::unique_ptr<T> order)
        {
            if (order)
            {
                m_orders.push_back(std::move(order));
            }
        }

        [[nodiscard]] std::size_t Size() const noexcept
        {
            return m_orders.size();
        }

        [[nodiscard]] T& operator[](std::size_t index)
        {
            return *m_orders.at(index);
        }

        [[nodiscard]] const T& operator[](std::size_t index) const
        {
            return *m_orders.at(index);
        }

        [[nodiscard]] const std::string& GetName() const noexcept
        {
            return m_name;
        }

        [[nodiscard]] double TotalCost() const
        {
            return std::accumulate(m_orders.begin(), m_orders.end(), 0.0, [](double total, const std::unique_ptr<T>& order) {
                return total + order->CalculateDeliveryCost();
            });
        }

        [[nodiscard]] const std::vector<std::unique_ptr<T>>& Items() const noexcept
        {
            return m_orders;
        }

        std::vector<std::unique_ptr<T>> ReleaseAll()
        {
            return std::exchange(m_orders, {});
        }

        template <typename U>
        requires std::derived_from<U, T>
        void TakeAll(OrderCatalog<U>& other)
        {
            auto released = other.ReleaseAll();
            std::ranges::move(released, std::back_inserter(m_orders));
        }

    private:
        std::string m_name{};
        std::vector<std::unique_ptr<T>> m_orders{};
    };

} // namespace courier
