#pragma once

#include <vulkan/vulkan.h>
#include <vector>

namespace Hexacore {
    class VulkanSwapchain {
    public:
        VulkanSwapchain();
        ~VulkanSwapchain();

        void Init();
    private:
        VkSwapchainKHR m_Swapchain;
        std::vector<VkImage> m_Images;
    };
}
