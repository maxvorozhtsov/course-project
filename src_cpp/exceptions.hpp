#pragma once

#include <stdexcept>
#include <string>

namespace courier
{

    class DeliveryException : public std::runtime_error
    {
    public:
        explicit DeliveryException(const std::string& message)
            : std::runtime_error{ message }
        {
        }
    };

    class CourierOverloadException : public DeliveryException
    {
    public:
        explicit CourierOverloadException(const std::string& message)
            : DeliveryException{ message }
        {
        }
    };

    class OrderRuleException : public DeliveryException
    {
    public:
        explicit OrderRuleException(const std::string& message)
            : DeliveryException{ message }
        {
        }
    };

    class CargoRuleException : public DeliveryException
    {
    public:
        explicit CargoRuleException(const std::string& message)
            : DeliveryException{ message }
        {
        }
    };

    class ConfirmationRequiredException : public DeliveryException
    {
    public:
        explicit ConfirmationRequiredException(const std::string& message)
            : DeliveryException{ message }
        {
        }
    };

    class InvalidCargoException : public std::logic_error
    {
    public:
        explicit InvalidCargoException(const std::string& message)
            : std::logic_error{ message }
        {
        }
    };

    class InvalidCourierException : public std::logic_error
    {
    public:
        explicit InvalidCourierException(const std::string& message)
            : std::logic_error{ message }
        {
        }
    };

} // namespace courier
