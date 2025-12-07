#include <iostream>
#include <limits>
#include <type_traits>
#include <exception>
#include <string>

// Custom exception type to signal numeric overflow or underflow conditions
class NumericOverflowException : public std::exception {
public:
    explicit NumericOverflowException(const std::string& message)
        : _message(message) {}

    const char* what() const noexcept override {
        return _message.c_str();
    }

private:
    std::string _message;
};


template <typename T>
T add_numbers(T const& start, T const& increment, unsigned long int const& steps)
{
    T result = start;

    for (unsigned long int i = 0; i < steps; ++i)
    {
        // Check for overflow or underflow before adding
        if constexpr (std::is_integral_v<T>)
        {
            if ((increment > 0) && (result > std::numeric_limits<T>::max() - increment))
            {
                // Instead of printing and returning, signal the problem with an exception
                throw NumericOverflowException("Overflow detected during addition in add_numbers.");
            }
            if ((increment < 0) && (result < std::numeric_limits<T>::min() - increment))
            {
                // Underflow condition when adding a negative increment
                throw NumericOverflowException("Underflow detected during addition in add_numbers.");
            }
        }

        result += increment;
    }

    return result;
}


template <typename T>
T subtract_numbers(T const& start, T const& decrement, unsigned long int const& steps)
{
    T result = start;

    for (unsigned long int i = 0; i < steps; ++i)
    {
        // Check for underflow or overflow before subtracting
        if constexpr (std::is_integral_v<T>)
        {
            // Underflow: subtracting a positive decrement would drop below the minimum
            if ((decrement > 0) && (result < std::numeric_limits<T>::min() + decrement))
            {
                throw NumericOverflowException("Underflow detected during subtraction in subtract_numbers.");
            }

            // Overflow: subtracting a negative decrement is like adding a positive amount
            if ((decrement < 0) && (result > std::numeric_limits<T>::max() + decrement))
            {
                throw NumericOverflowException("Overflow detected during subtraction in subtract_numbers.");
            }
        }

        result -= decrement;
    }

    return result;
}


template <typename T>
void test_overflow(int& successCount, int& failureCount)
{
    // START DO NOT CHANGE
    const unsigned long int steps = 5;
    const T increment = std::numeric_limits<T>::max() / steps;
    const T start = 0;

    std::cout << "Overflow Test of Type = " << typeid(T).name() << std::endl;
    // END DO NOT CHANGE

    // Test case: expected to complete without overflow
    std::cout << "\tAdding Numbers Without Overflow (" << +start << ", " << +increment << ", " << steps << ") = ";
    try
    {
        T result = add_numbers<T>(start, increment, steps);
        std::cout << +result << std::endl;
        ++successCount;
    }
    catch (const NumericOverflowException& ex)
    {
        std::cout << "[Exception] " << ex.what() << std::endl;
        ++failureCount;
    }

    // Test case: expected to trigger overflow
    std::cout << "\tAdding Numbers With Overflow (" << +start << ", " << +increment << ", " << (steps + 1) << ") = ";
    try
    {
        T result = add_numbers<T>(start, increment, steps + 1);
        std::cout << +result << std::endl;
        ++successCount;
    }
    catch (const NumericOverflowException& ex)
    {
        std::cout << "[Exception] " << ex.what() << std::endl;
        ++failureCount;
    }
}

template <typename T>
void test_underflow(int& successCount, int& failureCount)
{
    // START DO NOT CHANGE
    const unsigned long int steps = 5;
    const T decrement = std::numeric_limits<T>::max() / steps;
    const T start = std::numeric_limits<T>::max();

    std::cout << "Underflow Test of Type = " << typeid(T).name() << std::endl;
    // END DO NOT CHANGE

    // Test case: expected to complete without underflow
    std::cout << "\tSubtracting Numbers Without Overflow (" << +start << ", " << +decrement << ", " << steps << ") = ";
    try
    {
        auto result = subtract_numbers<T>(start, decrement, steps);
        std::cout << +result << std::endl;
        ++successCount;
    }
    catch (const NumericOverflowException& ex)
    {
        std::cout << "[Exception] " << ex.what() << std::endl;
        ++failureCount;
    }

    // Test case: expected to trigger underflow/overflow
    std::cout << "\tSubtracting Numbers With Overflow (" << +start << ", " << +decrement << ", " << (steps + 1) << ") = ";
    try
    {
        auto result = subtract_numbers<T>(start, decrement, steps + 1);
        std::cout << +result << std::endl;
        ++successCount;
    }
    catch (const NumericOverflowException& ex)
    {
        std::cout << "[Exception] " << ex.what() << std::endl;
        ++failureCount;
    }
}

void do_overflow_tests(const std::string& star_line)
{
    std::cout << std::endl << star_line << std::endl;
    std::cout << "*** Running Overflow Tests ***" << std::endl;
    std::cout << star_line << std::endl;

    int successCount = 0;
    int failureCount = 0;

    // Testing C++ primitive types
    // signed integers
    test_overflow<char>(successCount, failureCount);
    test_overflow<wchar_t>(successCount, failureCount);
    test_overflow<short int>(successCount, failureCount);
    test_overflow<int>(successCount, failureCount);
    test_overflow<long>(successCount, failureCount);
    test_overflow<long long>(successCount, failureCount);

    // unsigned integers
    test_overflow<unsigned char>(successCount, failureCount);
    test_overflow<unsigned short int>(successCount, failureCount);
    test_overflow<unsigned int>(successCount, failureCount);
    test_overflow<unsigned long>(successCount, failureCount);
    test_overflow<unsigned long long>(successCount, failureCount);

    // real numbers
    test_overflow<float>(successCount, failureCount);
    test_overflow<double>(successCount, failureCount);
    test_overflow<long double>(successCount, failureCount);

    std::cout << std::endl
              << "Overflow Tests Summary: "
              << successCount << " succeeded, "
              << failureCount << " failed."
              << std::endl;
}

void do_underflow_tests(const std::string& star_line)
{
    std::cout << std::endl << star_line << std::endl;
    std::cout << "*** Running Underflow Tests ***" << std::endl;
    std::cout << star_line << std::endl;

    int successCount = 0;
    int failureCount = 0;

    // Testing C++ primitive types
    // signed integers
    test_underflow<char>(successCount, failureCount);
    test_underflow<wchar_t>(successCount, failureCount);
    test_underflow<short int>(successCount, failureCount);
    test_underflow<int>(successCount, failureCount);
    test_underflow<long>(successCount, failureCount);
    test_underflow<long long>(successCount, failureCount);

    // unsigned integers
    test_underflow<unsigned char>(successCount, failureCount);
    test_underflow<unsigned short int>(successCount, failureCount);
    test_underflow<unsigned int>(successCount, failureCount);
    test_underflow<unsigned long>(successCount, failureCount);
    test_underflow<unsigned long long>(successCount, failureCount);

    // real numbers
    test_underflow<float>(successCount, failureCount);
    test_underflow<double>(successCount, failureCount);
    test_underflow<long double>(successCount, failureCount);

    std::cout << std::endl
              << "Underflow Tests Summary: "
              << successCount << " succeeded, "
              << failureCount << " failed."
              << std::endl;
}


int main()
{
//  create a string of "*" to use in the console
    const std::string star_line = std::string(50, '*');

    std::cout << "Starting Numeric Underflow / Overflow Tests!" << std::endl;

    do_overflow_tests(star_line);
    do_underflow_tests(star_line);

    std::cout << std::endl << "All Numeric Underflow / Overflow Tests Complete!" << std::endl;

    return 0;
}