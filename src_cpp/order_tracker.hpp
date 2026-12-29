#pragma once

#include <string>
#include <string_view>

namespace courier
{

    class BaseOrder;

    class OrderTracker
    {
    public:
        explicit OrderTracker(std::string_view name);

        void Accept(const BaseOrder& order) const;

    private:
        std::string m_name{};
    };

} // namespace courier
