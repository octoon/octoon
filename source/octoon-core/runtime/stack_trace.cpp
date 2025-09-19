#include <octoon/runtime/stack_trace.h>
#include <iostream>
#include <sstream>

#if defined(_WIN32)
#   include <windows.h>
#   include <dbghelp.h>
#   include <psapi.h>
#   pragma comment(lib, "dbghelp.lib")
#   pragma comment(lib, "psapi.lib")
#elif defined(__linux__) || defined(__APPLE__)
#   include <execinfo.h>
#   include <cxxabi.h>
#   include <dlfcn.h>
#endif

namespace octoon
{
    std::string StackFrame::toString() const
    {
        std::ostringstream oss;
        oss << "0x" << std::hex << address << std::dec;

        if (!function.empty())
        {
            oss << " in " << function;
        }

        if (!file.empty())
        {
            oss << " at " << file;
            if (line > 0)
            {
                oss << ":" << line;
            }
        }

        if (!module.empty())
        {
            oss << " [" << module << "]";
        }

        return oss.str();
    }

    StackTrace::StackTrace()
    {
    }

    StackTrace StackTrace::capture(std::size_t skip, std::size_t maxFrames)
    {
        StackTrace trace;
        trace.captureStackTrace(skip + 1, maxFrames); // +1 to skip this function
        return trace;
    }

    const std::vector<StackFrame>& StackTrace::getFrames() const noexcept
    {
        return frames_;
    }

    std::string StackTrace::toString() const
    {
        std::ostringstream oss;
        oss << "Stack trace (" << frames_.size() << " frames):\n";

        for (std::size_t i = 0; i < frames_.size(); ++i)
        {
            oss << "  #" << i << ": " << frames_[i].toString() << "\n";
        }

        return oss.str();
    }

    void StackTrace::print() const
    {
        std::cout << toString() << std::flush;
    }

#if defined(_WIN32)
    void StackTrace::captureStackTrace(std::size_t skip, std::size_t maxFrames)
    {
        // 初始化符号处理
        HANDLE process = GetCurrentProcess();
        HANDLE thread = GetCurrentThread();

        SymInitialize(process, nullptr, TRUE);
        SymSetOptions(SYMOPT_LOAD_LINES | SYMOPT_DEFERRED_LOADS);

        // 获取当前线程上下文
        CONTEXT context;
        RtlCaptureContext(&context);

        // 设置堆栈帧结构
        STACKFRAME64 stackFrame = {};
#ifdef _M_X64
        stackFrame.AddrPC.Offset = context.Rip;
        stackFrame.AddrPC.Mode = AddrModeFlat;
        stackFrame.AddrFrame.Offset = context.Rbp;
        stackFrame.AddrFrame.Mode = AddrModeFlat;
        stackFrame.AddrStack.Offset = context.Rsp;
        stackFrame.AddrStack.Mode = AddrModeFlat;
        DWORD machineType = IMAGE_FILE_MACHINE_AMD64;
#else
        stackFrame.AddrPC.Offset = context.Eip;
        stackFrame.AddrPC.Mode = AddrModeFlat;
        stackFrame.AddrFrame.Offset = context.Ebp;
        stackFrame.AddrFrame.Mode = AddrModeFlat;
        stackFrame.AddrStack.Offset = context.Esp;
        stackFrame.AddrStack.Mode = AddrModeFlat;
        DWORD machineType = IMAGE_FILE_MACHINE_I386;
#endif

        std::size_t frameCount = 0;
        std::size_t skipCount = 0;

        while (frameCount < maxFrames)
        {
            if (!StackWalk64(machineType, process, thread, &stackFrame, &context,
                nullptr, SymFunctionTableAccess64, SymGetModuleBase64, nullptr))
            {
                break;
            }

            if (stackFrame.AddrPC.Offset == 0)
                break;

            // 跳过指定数量的帧
            if (skipCount < skip)
            {
                skipCount++;
                continue;
            }

            StackFrame frame;
            frame.address = stackFrame.AddrPC.Offset;

            // 获取符号信息
            char symbolBuffer[sizeof(SYMBOL_INFO) + MAX_SYM_NAME * sizeof(TCHAR)];
            PSYMBOL_INFO symbol = (PSYMBOL_INFO)symbolBuffer;
            symbol->SizeOfStruct = sizeof(SYMBOL_INFO);
            symbol->MaxNameLen = MAX_SYM_NAME;

            DWORD64 displacement = 0;
            if (SymFromAddr(process, stackFrame.AddrPC.Offset, &displacement, symbol))
            {
                frame.function = symbol->Name;
            }

            // 获取文件和行号信息
            IMAGEHLP_LINE64 line = {};
            line.SizeOfStruct = sizeof(IMAGEHLP_LINE64);
            DWORD lineDisplacement = 0;
            if (SymGetLineFromAddr64(process, stackFrame.AddrPC.Offset, &lineDisplacement, &line))
            {
                frame.file = line.FileName;
                frame.line = line.LineNumber;
            }

            // 获取模块信息
            IMAGEHLP_MODULE64 moduleInfo = {};
            moduleInfo.SizeOfStruct = sizeof(IMAGEHLP_MODULE64);
            if (SymGetModuleInfo64(process, stackFrame.AddrPC.Offset, &moduleInfo))
            {
                frame.module = moduleInfo.ModuleName;
            }

            frames_.push_back(frame);
            frameCount++;
        }

        SymCleanup(process);
    }

#elif defined(__linux__) || defined(__APPLE__)
    void StackTrace::captureStackTrace(std::size_t skip, std::size_t maxFrames)
    {
        void* addresses[maxFrames + skip];
        int addressCount = backtrace(addresses, maxFrames + skip);

        if (addressCount <= static_cast<int>(skip))
            return;

        char** symbols = backtrace_symbols(addresses, addressCount);
        if (!symbols)
            return;

        for (int i = static_cast<int>(skip); i < addressCount; ++i)
        {
            StackFrame frame;
            frame.address = reinterpret_cast<std::uintptr_t>(addresses[i]);

            // 解析符号
            std::string symbolStr = symbols[i];
            frame.module = symbolStr;

            // 尝试解析函数名
            Dl_info info;
            if (dladdr(addresses[i], &info) && info.dli_sname)
            {
                int status = 0;
                char* demangled = abi::__cxa_demangle(info.dli_sname, nullptr, nullptr, &status);
                if (status == 0 && demangled)
                {
                    frame.function = demangled;
                    free(demangled);
                }
                else
                {
                    frame.function = info.dli_sname;
                }

                if (info.dli_fname)
                {
                    frame.module = info.dli_fname;
                }
            }

            frames_.push_back(frame);
        }

        free(symbols);
    }

#else
    void StackTrace::captureStackTrace(std::size_t skip, std::size_t maxFrames)
    {
        // 平台不支持堆栈跟踪
        StackFrame frame;
        frame.function = "<stack trace not supported on this platform>";
        frames_.push_back(frame);
    }
#endif
}