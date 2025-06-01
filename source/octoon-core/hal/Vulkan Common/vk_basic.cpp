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

        std::vector<const char*>
        VulkanHelper::getRequiredExtensions(bool enableValidationLayers) noexcept
        {
            std::vector<const char*> extensions;

            unsigned int glfwExtensionCount = 0;
            const char** glfwExtensions;
            glfwExtensions = glfwGetRequiredInstanceExtensions(&glfwExtensionCount);

            for (unsigned int i = 0; i < glfwExtensionCount; i++)
                extensions.push_back(glfwExtensions[i]);

            if (enableValidationLayers)
                extensions.push_back(VK_EXT_DEBUG_UTILS_EXTENSION_NAME);

            return extensions;
        }
    }
}
