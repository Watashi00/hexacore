#pragma once

#include <vulkan/vulkan.h>

namespace Hexacore {
    class VulkanContext {
    public:
        VulkanContext();
        ~VulkanContext();

        void Init();
    private:
        VkInstance m_Instance;
        VkDebugUtilsMessengerEXT m_DebugMessenger;
    };
}
