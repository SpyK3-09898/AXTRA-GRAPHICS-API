
#include "Axtra/status.hpp"
#define AXTRA_IMPL

#include <Axtra/Axtra.hpp>
#include <GLFW/glfw3.h>

int main(){
	
	if(!glfwInit())
		throw "Cannot Initialize GLFW";
	    GLFWwindow* window = glfwCreateWindow(
        1280,
        720,
        "Project",
        nullptr,
        nullptr
    	);
    if (!window)
    {
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);

	AXTR_Instance Instance;
    AXTR_GraphicContext Context;
	AxtraStatus CreateInstStatus = AXTR_createInstance(&Instance);

    PhysicalDeviceDependencies Dependencies = {};
    AXTR_QueueDependencies QDep;

    Instance.setContext(Context, 1);

	AXTR_PhysicalDeviceArray PhysicalDevices{};
	AxtraStatus GetPDevStatus = AXTR_getPhysicalDevices(&Instance, &PhysicalDevices);
	PhysicalDevices.filter_dependencies(Dependencies);

	AXTR_PhysicalDevice* Device = PhysicalDevices.get_better_status();
	Instance.setDevice(Device);
    Instance.setQueues(QDep);

	AXTR_NativeWindow Window;
	AxtraStatus SetSurfaceStatus = Instance.getContext(1)->setSurface(Window);

	while (!glfwWindowShouldClose(window))
    {
        glfwSwapBuffers(window);
        glfwPollEvents();
    }
	
	return 0;
}