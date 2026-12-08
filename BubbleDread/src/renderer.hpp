#pragma once
#define GLFW_INCLUDE_VULKAN
#include <GLFW/glfw3.h>
#include <vulkan/vulkan.h>
#include <cstdint>
#include <iostream>

class Renderer {
	public:
		Renderer();
		~Renderer();
		bool init();
		void run();
	
	private:
		void cleanUp();
		
	private:
		GLFWwindow* window{nullptr};
		uint16_t width{1080};
		uint16_t height{780};


};


