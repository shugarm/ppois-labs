#pragma once

#include <cmath>
#include <functional>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace testing {

struct TestCase {
    std::string name;
    std::function<void()> body;
};

class AssertionFailure : public std::runtime_error {
public:
    explicit AssertionFailure(const std::string& message) : std::runtime_error(message) {}
};

inline std::vector<TestCase>& registry() {
    static std::vector<TestCase> cases;
    return cases;
}

struct Registrar {
    Registrar(const std::string& name, std::function<void()> body) { registry().push_back({name, std::move(body)}); }
};

inline void check(bool condition, const std::string& expression, const char* file, int line) {
    if (!condition) {
        std::ostringstream message;
        message << file << ":" << line << ": check failed: " << expression;
        throw AssertionFailure(message.str());
    }
}

inline bool nearlyEqual(double left, double right) { return std::fabs(left - right) < 1e-6; }

}  // namespace testing

#define TEST(name)                                           \
    static void name();                                      \
    static testing::Registrar registrar_##name(#name, name); \
    static void name()

#define CHECK(condition) testing::check((condition), #condition, __FILE__, __LINE__)

#define CHECK_EQ(actual, expected) testing::check((actual) == (expected), #actual " == " #expected, __FILE__, __LINE__)

#define CHECK_NEAR(actual, expected) \
    testing::check(testing::nearlyEqual((actual), (expected)), #actual " ~= " #expected, __FILE__, __LINE__)

#define CHECK_THROWS(expression, ExceptionType)                                            \
    do {                                                                                   \
        bool thrown = false;                                                               \
        try {                                                                              \
            (void)(expression);                                                            \
        } catch (const ExceptionType&) {                                                   \
            thrown = true;                                                                 \
        }                                                                                  \
        testing::check(thrown, #expression " throws " #ExceptionType, __FILE__, __LINE__); \
    } while (false)
