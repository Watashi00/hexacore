#include "./VulkanContext.h"
#include "core/Logger.h"

namespace Hexacore {
    VulkanContext::VulkanContext() : m_Instance(VK_NULL_HANDLE), m_DebugMessenger(VK_NULL_HANDLE) {
    }

    VulkanContext::~VulkanContext() {
        // vkDestroyInstance(m_Instance, nullptr);
    }

    void VulkanContext::Init() {
        HEXA_CORE_INFO("Initializing Vulkan Context...");
        // TODO: Create VkInstance, Setup Debug Messenger
    }
}
