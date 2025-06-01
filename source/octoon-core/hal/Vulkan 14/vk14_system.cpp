#include <octoon/hal/vulkan/vk_system.h>

namespace octoon
{
    namespace hal
    {
        OctoonImplementSingleton(VulkanSystem);

        VulkanSystem::VulkanSystem() noexcept
            : instance_(VK_NULL_HANDLE)
            , initialized_(false)
        {
        }

        VulkanSystem::~VulkanSystem() noexcept
        {
            this->close();
        }

        bool
        VulkanSystem::open() noexcept
        {
            if (initialized_)
                return true;

            VkApplicationInfo appInfo = {};
            appInfo.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
            appInfo.pApplicationName = "Octoon";
            appInfo.applicationVersion = VK_MAKE_VERSION(1, 0, 0);
            appInfo.pEngineName = "Octoon Engine";
            appInfo.engineVersion = VK_MAKE_VERSION(1, 0, 0);
            appInfo.apiVersion = VK_API_VERSION_1_0;

            VkInstanceCreateInfo createInfo = {};
            createInfo.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
            createInfo.pApplicationInfo = &appInfo;

            if (vkCreateInstance(&createInfo, nullptr, &instance_) != VK_SUCCESS)
            {
                close();
                return false;
            }

            initialized_ = true;
            return true;
        }

        void
        VulkanSystem::close() noexcept
        {
            if (instance_)
            {
                vkDestroyInstance(instance_, nullptr);
                instance_ = VK_NULL_HANDLE;
            }
            initialized_ = false;
        }

        VkInstance
        VulkanSystem::getInstance() const noexcept
        {
            return instance_;
        }

        bool
        VulkanSystem::isInitialized() const noexcept
        {
            return initialized_;
        }
    }
}
