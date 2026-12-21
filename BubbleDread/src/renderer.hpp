#pragma once
#define GLFW_INCLUDE_VULKAN
#include <GLFW/glfw3.h>
#include <vulkan/vulkan.h>
#include <cstdint>
#include <iostream>
#include <vector>
#include <print>
#include <array>


struct VmaAllocator_T;
typedef struct VmaAllocator_T* VmaAllocator;
struct VmaAllocation_T;
typedef struct VmaAllocation_T* VmaAllocation;

struct FrameResources {
	VkCommandPool commandPool{VK_NULL_HANDLE};
	VkCommandBuffer commandbuffer{VK_NULL_HANDLE};
	VkSemaphore imageAcquiredSemaphore{VK_NULL_HANDLE};
};


class Renderer {
	public:
		Renderer();
		~Renderer();
		bool init();
		void run();
	
	private:
		void cleanUp();
		bool initVulkan();

		bool createInstance();
		bool createSurface();

		// device
		VkPhysicalDevice findPhysicalDevice();
		bool findGraphicQueue();
		bool createDevice(VkPhysicalDevice physicalDevice);
	
		// allocator
		bool initializeVMA();
		
	private:
		GLFWwindow* window{nullptr};
		constexpr static uint16_t width{1020};
		constexpr static uint16_t height{720};
		constexpr static VkFormat swapchanFormat{VK_FORMAT_B8G8R8A8_SRGB};

		VkInstance instance{VK_NULL_HANDLE};
		VkSurfaceKHR surface{VK_NULL_HANDLE};

		// device
		VkDevice device{VK_NULL_HANDLE};
		VkPhysicalDevice physicalDevice{VK_NULL_HANDLE};

		//queue family
		uint32_t gfxQueueFamIdx{UINT32_MAX};
		VkQueue gfxQueue{VK_NULL_HANDLE};

		// Allocator
		VmaAllocator vmaAllocator{VK_NULL_HANDLE};

		//swapchain 
		VkSwapchainKHR swapchain{VK_NULL_HANDLE};
		std::vector<VkImage> swapchainImages{};
		std::vector<VkImageView> swapchainImageViews{};
		std::vector<VkSemaphore> renderCompleteSemaphores{};
		bool requireSwapchainRecreate{false};
		uint32_t swapchainWidth{};
		uint32_t swapchainHeight{};

};


