#ifndef OCTOON_EXCEPTION_HANDLER_H_
#define OCTOON_EXCEPTION_HANDLER_H_

#include <octoon/runtime/except.h>
#include <octoon/runtime/stack_trace.h>
#include <iostream>
#include <functional>

namespace octoon
{
    // 异常处理工具类
    class OCTOON_EXPORT ExceptionHandler
    {
    public:
        // 设置全局异常处理器
        static void setGlobalHandler(std::function<void(const std::exception&)> handler);

        // 打印异常信息，包括堆栈跟踪
        static void printException(const std::exception& e, std::ostream& os = std::cerr);

        // 打印Octoon异常信息
        static void printOctoonException(const exception& e, std::ostream& os = std::cerr);

        // 执行函数并处理异常
        template<typename Func>
        static auto safeExecute(Func&& func, const std::string& context = "") -> decltype(func())
        {
            try
            {
                return func();
            }
            catch (const octoon::exception& e)
            {
                std::cerr << "\n=== Octoon Exception Caught ===" << std::endl;
                if (!context.empty())
                    std::cerr << "Context: " << context << std::endl;
                printOctoonException(e);
                throw;
            }
            catch (const std::exception& e)
            {
                std::cerr << "\n=== Standard Exception Caught ===" << std::endl;
                if (!context.empty())
                    std::cerr << "Context: " << context << std::endl;
                printException(e);

                // 添加当前堆栈跟踪
                auto stackTrace = StackTrace::capture(1);
                std::cerr << "\nCurrent stack trace:\n" << stackTrace.toString() << std::endl;
                throw;
            }
            catch (...)
            {
                std::cerr << "\n=== Unknown Exception Caught ===" << std::endl;
                if (!context.empty())
                    std::cerr << "Context: " << context << std::endl;

                // 添加当前堆栈跟踪
                auto stackTrace = StackTrace::capture(1);
                std::cerr << "Current stack trace:\n" << stackTrace.toString() << std::endl;
                throw;
            }
        }

    private:
        static std::function<void(const std::exception&)> globalHandler_;
    };

    // 便利宏，用于包装可能抛出异常的代码
    #define OCTOON_SAFE_EXECUTE(code, context) \
        octoon::ExceptionHandler::safeExecute([&]() { return (code); }, context)

    // 便利宏，用于包装void函数
    #define OCTOON_SAFE_EXECUTE_VOID(code, context) \
        octoon::ExceptionHandler::safeExecute([&]() { code; return 0; }, context)
}

#endif