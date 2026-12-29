#include "dispatch.hpp"

#include <algorithm>
#include <iterator>
#include <numeric>
#include <ranges>
#include <sstream>
#include <stdexcept>
#include <utility>

namespace courier
{

    Money TotalFees(std::span<const Money> amounts)
    {
        return std::accumulate(amounts.begin(), amounts.end(), Money{}, [](Money sum, const Money& amount) {
            return sum + amount;
        });
    }

    std::string DescribePayment(const Payment& payment)
    {
        std::ostringstream out;
        std::visit(Overloaded{
            [&out](const Cash& cash) {
                out << "наличными " << cash.amount;
            },
            [&out](const Card& card) {
                out << "картой *" << card.lastDigits << " " << card.amount;
            },
            [&out](const Waiver& waiver) {
                out << "списан: " << waiver.reason;
            },
        }, payment);
        return out.str();
    }

    Money PaidAmount(const Payment& payment)
    {
        Money paid{};
        std::visit([&paid](const auto& concrete) {
            if constexpr (requires { concrete.amount; })
            {
                paid += concrete.amount;
            }
        }, payment);
        return paid;
    }

    LateFeeCalculator::LateFeeCalculator(std::function<Money(int)> policy)
        : m_policy{ std::move(policy) }
    {
        if (!m_policy)
        {
            throw std::invalid_argument{ "LateFeeCalculator: политика не задана." };
        }
    }

    void LateFeeCalculator::SetPolicy(std::function<Money(int)> policy)
    {
        if (!policy)
        {
            throw std::invalid_argument{ "LateFeeCalculator: политика не задана." };
        }
        m_policy = std::move(policy);
    }

    Money LateFeeCalculator::FeeFor(int overdueDays) const
    {
        return m_policy(overdueDays);
    }

    void DispatchService::AddOrder(std::unique_ptr<BaseOrder> order)
    {
        if (order)
        {
            m_orders.push_back(std::move(order));
        }
    }

    std::size_t DispatchService::OrderCount() const noexcept
    {
        return m_orders.size();
    }

    const std::vector<std::unique_ptr<BaseOrder>>& DispatchService::Orders() const noexcept
    {
        return m_orders;
    }

    const BaseOrder* DispatchService::FindByAddress(std::string_view address) const
    {
        const auto it = std::ranges::find_if(m_orders, [address](const auto& order) {
            return order->GetDeliveryAddress() == address;
        });
        return it != m_orders.end() ? it->get() : nullptr;
    }

    const BaseOrder* DispatchService::FindById(BaseOrder::IdType id) const
    {
        const auto it = std::ranges::find_if(m_orders, [id](const auto& order) {
            return order->GetOrderId() == id;
        });
        return it != m_orders.end() ? it->get() : nullptr;
    }

    const BaseOrder* DispatchService::CheapestOrder() const
    {
        const auto it = std::ranges::min_element(m_orders, [](const auto& left, const auto& right) {
            return left->CalculateDeliveryCost() < right->CalculateDeliveryCost();
        });
        return it != m_orders.end() ? it->get() : nullptr;
    }

    const BaseOrder* DispatchService::MostExpensiveOrder() const
    {
        const auto it = std::ranges::max_element(m_orders, [](const auto& left, const auto& right) {
            return left->CalculateDeliveryCost() < right->CalculateDeliveryCost();
        });
        return it != m_orders.end() ? it->get() : nullptr;
    }

    bool DispatchService::HasFragileExpress() const
    {
        return std::ranges::any_of(m_orders, [](const auto& order) {
            return order->GetOrderType() == "Экспресс" && order->GetIsFragile();
        });
    }

    std::vector<const BaseOrder*> DispatchService::OrdersByType(std::string_view orderType) const
    {
        std::vector<const BaseOrder*> allOrders;
        allOrders.reserve(m_orders.size());
        std::ranges::transform(m_orders, std::back_inserter(allOrders), [](const auto& order) {
            return order.get();
        });

        std::vector<const BaseOrder*> result;
        std::ranges::copy_if(allOrders, std::back_inserter(result), [orderType](const BaseOrder* order) {
            return std::string_view{ order->GetOrderType() } == orderType;
        });
        return result;
    }

    std::vector<double> DispatchService::CalculateAllCosts() const
    {
        std::vector<double> costs;
        costs.reserve(m_orders.size());
        std::ranges::transform(m_orders, std::back_inserter(costs), [](const auto& order) {
            return order->CalculateDeliveryCost();
        });
        return costs;
    }

    std::vector<std::string> DispatchService::ExpressRecipients() const
    {
        const auto isExpress = [](const auto& order) {
            return order->GetOrderType() == "Экспресс";
        };
        const auto recipientOf = [](const auto& order) {
            return std::string{ order->GetRecipientName() };
        };

        std::vector<std::string> recipients;
        std::ranges::copy(m_orders | std::views::filter(isExpress) | std::views::transform(recipientOf),
            std::back_inserter(recipients));
        return recipients;
    }

    void DispatchService::SortByCostDescending()
    {
        std::ranges::sort(m_orders, [](const auto& left, const auto& right) {
            return left->CalculateDeliveryCost() > right->CalculateDeliveryCost();
        });
    }

    void DispatchService::RemovePickupOrders()
    {
        const auto removed = std::ranges::remove_if(m_orders, [](const auto& order) {
            return order->GetOrderType() == "Самовывоз";
        });
        m_orders.erase(removed.begin(), removed.end());
    }

    void DispatchService::EnqueuePickup(std::string recipient)
    {
        m_pickupQueue.push_back(std::move(recipient));
    }

    bool DispatchService::RemoveFromQueue(std::string_view recipient)
    {
        const auto it = std::ranges::find(m_pickupQueue, std::string{ recipient });
        if (it == m_pickupQueue.end())
        {
            return false;
        }
        m_pickupQueue.erase(it);
        return true;
    }

    const std::list<std::string>& DispatchService::PickupQueue() const noexcept
    {
        return m_pickupQueue;
    }

    void DispatchService::AddDebt(const std::string& recipient, Money amount)
    {
        m_debts[recipient] += amount;
    }

    Money DispatchService::TotalDebt() const
    {
        std::vector<Money> amounts;
        amounts.reserve(m_debts.size());
        std::ranges::transform(m_debts, std::back_inserter(amounts), [](const auto& entry) {
            return entry.second;
        });
        return TotalFees(amounts);
    }

    const std::map<std::string, Money>& DispatchService::Debts() const noexcept
    {
        return m_debts;
    }

    const std::array<Money, 3>& DispatchService::StorageRates() const noexcept
    {
        return m_storageRates;
    }

    void DispatchService::AddTask(DeliveryTask task)
    {
        m_tasks.push_back(std::move(task));
    }

    const std::vector<DeliveryTask>& DispatchService::Tasks() const noexcept
    {
        return m_tasks;
    }

    std::vector<DeliveryTask> DispatchService::ArchiveTasks() const
    {
        std::vector<DeliveryTask> archive;
        archive.reserve(m_tasks.size());
        std::ranges::copy(m_tasks, std::back_inserter(archive));
        return archive;
    }

    std::vector<Money> DispatchService::CalculateLateFees(const LateFeeCalculator& calculator) const
    {
        std::vector<Money> fees;
        fees.reserve(m_tasks.size());
        std::ranges::transform(m_tasks, std::back_inserter(fees), [&calculator](const DeliveryTask& task) {
            return calculator.FeeFor(task.overdueDays);
        });
        return fees;
    }

    std::size_t DispatchService::CountOverdueTasks() const
    {
        return static_cast<std::size_t>(std::ranges::count_if(m_tasks, [this](const DeliveryTask& task) {
            return task.overdueDays > m_overdueLimitDays;
        }));
    }

    void DispatchService::SetOverdueLimit(int overdueDays) noexcept
    {
        m_overdueLimitDays = overdueDays;
    }

    void DispatchService::RemoveReturnedTasks()
    {
        std::erase_if(m_tasks, [](const DeliveryTask& task) {
            return task.returned;
        });
    }

} // namespace courier
