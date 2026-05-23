#include "VulkanSwapchain.h"
#include "core/Logger.h"

namespace Hexacore {
    VulkanSwapchain::VulkanSwapchain() : m_Swapchain(VK_NULL_HANDLE) {
    }

    VulkanSwapchain::~VulkanSwapchain() {
    }

    void VulkanSwapchain::Init() {
        HEXA_CORE_INFO("Initializing Vulkan Swapchain...");
    }
}
