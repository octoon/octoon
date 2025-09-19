#include <octoon/runtime/exception_handler.h>
#include <typeinfo>

namespace octoon
{
    std::function<void(const std::exception&)> ExceptionHandler::globalHandler_;

    void ExceptionHandler::setGlobalHandler(std::function<void(const std::exception&)> handler)
    {
        globalHandler_ = std::move(handler);
    }

    void ExceptionHandler::printException(const std::exception& e, std::ostream& os)
    {
        os << "Exception type: " << typeid(e).name() << std::endl;
        os << "Message: " << e.what() << std::endl;

        // 如果有全局处理器，调用它
        if (globalHandler_)
        {
            globalHandler_(e);
        }
    }

    void ExceptionHandler::printOctoonException(const exception& e, std::ostream& os)
    {
        os << "Octoon Exception type: " << typeid(e).name() << std::endl;
        os << "Message: " << e.what() << std::endl;
        os << "Error code: " << e.code().value() << std::endl;

        // 打印堆栈跟踪
        const auto& stackTrace = e.stackTrace();
        if (!stackTrace.getFrames().empty())
        {
            os << "\nStack trace at exception creation:\n";
            os << stackTrace.toString() << std::endl;
        }

        // 如果有全局处理器，调用它
        if (globalHandler_)
        {
            globalHandler_(e);
        }
    }
}