#pragma once

#include "base_order.hpp"
#include "money.hpp"

#include <array>
#include <cstddef>
#include <functional>
#include <list>
#include <map>
#include <memory>
#include <span>
#include <string>
#include <string_view>
#include <variant>
#include <vector>

namespace courier
{

    struct DeliveryTask
    {
        std::string recipient{};
        std::string cargo{};
        int overdueDays{ 0 };
        bool returned{ false };
    };

    struct Cash
    {
        Money amount{};
    };

    struct Card
    {
        Money amount{};
        std::string lastDigits{};
    };

    struct Waiver
    {
        std::string reason{};
    };

    using Payment = std::variant<Cash, Card, Waiver>;

    template <typename... Handlers>
    struct Overloaded : Handlers...
    {
        using Handlers::operator()...;
    };

    template <typename... Handlers>
    Overloaded(Handlers...) -> Overloaded<Handlers...>;

    [[nodiscard]] Money TotalFees(std::span<const Money> amounts);
    [[nodiscard]] std::string DescribePayment(const Payment& payment);
    [[nodiscard]] Money PaidAmount(const Payment& payment);

    class LateFeeCalculator
    {
    public:
        explicit LateFeeCalculator(std::function<Money(int)> policy);

        void SetPolicy(std::function<Money(int)> policy);
        [[nodiscard]] Money FeeFor(int overdueDays) const;

    private:
        std::function<Money(int)> m_policy{};
    };

    class DispatchService
    {
    public:
        DispatchService() = default;

        void AddOrder(std::unique_ptr<BaseOrder> order);
        [[nodiscard]] std::size_t OrderCount() const noexcept;
        [[nodiscard]] const std::vector<std::unique_ptr<BaseOrder>>& Orders() const noexcept;

        [[nodiscard]] const BaseOrder* FindByAddress(std::string_view address) const;
        [[nodiscard]] const BaseOrder* FindById(BaseOrder::IdType id) const;
        [[nodiscard]] const BaseOrder* CheapestOrder() const;
        [[nodiscard]] const BaseOrder* MostExpensiveOrder() const;
        [[nodiscard]] bool HasFragileExpress() const;
        [[nodiscard]] std::vector<const BaseOrder*> OrdersByType(std::string_view orderType) const;
        [[nodiscard]] std::vector<double> CalculateAllCosts() const;
        [[nodiscard]] std::vector<std::string> ExpressRecipients() const;
        void SortByCostDescending();
        void RemovePickupOrders();

        void EnqueuePickup(std::string recipient);
        [[nodiscard]] bool RemoveFromQueue(std::string_view recipient);
        [[nodiscard]] const std::list<std::string>& PickupQueue() const noexcept;

        void AddDebt(const std::string& recipient, Money amount);
        [[nodiscard]] Money TotalDebt() const;
        [[nodiscard]] const std::map<std::string, Money>& Debts() const noexcept;

        [[nodiscard]] const std::array<Money, 3>& StorageRates() const noexcept;

        void AddTask(DeliveryTask task);
        [[nodiscard]] const std::vector<DeliveryTask>& Tasks() const noexcept;
        [[nodiscard]] std::vector<DeliveryTask> ArchiveTasks() const;
        [[nodiscard]] std::vector<Money> CalculateLateFees(const LateFeeCalculator& calculator) const;
        [[nodiscard]] std::size_t CountOverdueTasks() const;
        void SetOverdueLimit(int overdueDays) noexcept;
        void RemoveReturnedTasks();

    private:
        std::vector<std::unique_ptr<BaseOrder>> m_orders{};
        std::list<std::string> m_pickupQueue{};
        std::map<std::string, Money> m_debts{};
        std::array<Money, 3> m_storageRates{ Money{ 50 }, Money{ 100 }, Money{ 150 } };
        std::vector<DeliveryTask> m_tasks{};
        int m_overdueLimitDays{ 5 };
    };

} // namespace courier
