#pragma once

#include <string>

namespace courier
{

    class ITrackable
    {
    public:
        virtual ~ITrackable() = default;

        [[nodiscard]] virtual std::string GetTrackingCode() const = 0;
        [[nodiscard]] virtual std::string GetTrackingStatus() const = 0;
        [[nodiscard]] virtual bool IsTrackable() const = 0;
    };

} // namespace courier
