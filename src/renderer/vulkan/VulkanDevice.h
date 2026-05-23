#pragma once

#include <vulkan/vulkan.h>

namespace Hexacore {
    class VulkanDevice {
    public:
        VulkanDevice();
        ~VulkanDevice();

        void Init();
    private:
        VkPhysicalDevice m_PhysicalDevice = VK_NULL_HANDLE;
        VkDevice m_LogicalDevice = VK_NULL_HANDLE;
    };
}
