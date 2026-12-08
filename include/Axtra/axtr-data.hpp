
#pragma once

#include <vulkan/vulkan.h>

class AXTR_Instance;

/*
	- AXTRA INTERNAL DATA -
	Axtra Internal Shared data
*/
struct AXTR_InternalData{

	struct{
		VkInstance Main;
	} Instance;
};