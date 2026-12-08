#include "renderer.hpp"



Renderer::Renderer(){

}

Renderer::~Renderer(){
	cleanUp();
}

void Renderer::cleanUp(){
	if(window) glfwDestroyWindow(window);
	glfwTerminate();
}


bool Renderer::init(){
	glfwInit();
	glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
	glfwWindowHint(GLFW_RESIZABLE, GLFW_TRUE);

	window = glfwCreateWindow(width, height, "bubble draft", nullptr, nullptr);

	if(!window) throw std::runtime_error("window not created!!!!");
	return true;
}

void Renderer::run(){
	while(!glfwWindowShouldClose(window)){
		glfwPollEvents();
	}

}

