#include "vk_basic.h"

namespace octoon
{
    namespace hal
    {
        bool initVkExtension() noexcept
        {
            static bool initialized = false;
            if (initialized)
                return true;

            initialized = true;
            return true;
        }
    }
}