#ifndef OCTOON_STACK_TRACE_H_
#define OCTOON_STACK_TRACE_H_

#include <octoon/runtime/platform.h>
#include <string>
#include <vector>

namespace octoon
{
    struct OCTOON_EXPORT StackFrame
    {
        std::string function;
        std::string file;
        std::string module;
        std::size_t line;
        std::uintptr_t address;

        StackFrame() : line(0), address(0) {}

        std::string toString() const;
    };

    class OCTOON_EXPORT StackTrace
    {
    public:
        StackTrace();
        ~StackTrace() = default;

        // 捕获当前堆栈
        static StackTrace capture(std::size_t skip = 1, std::size_t maxFrames = 64);

        // 获取堆栈帧
        const std::vector<StackFrame>& getFrames() const noexcept;

        // 转换为字符串
        std::string toString() const;

        // 打印到控制台
        void print() const;

    private:
        std::vector<StackFrame> frames_;

        void captureStackTrace(std::size_t skip, std::size_t maxFrames);
    };
}

#endif