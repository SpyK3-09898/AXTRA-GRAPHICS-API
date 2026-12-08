
#pragma once

#include "instance.hpp"

#include "axtra-pdata.hpp"
#include "Axtra/status.hpp"
#include <Axtra/axtr-err.hpp>

/*
	- AXTRA GET PHYSICAL DEVICES -
	Find All User Physical Devices
*/
inline AxtraStatus AXTR_getPhysicalDevices(AXTR_Instance* Instance, AXTR_PhysicalDeviceArray* Array){

	// Get Count Of Devices
	uint32_t DeviceCount=0;
	VkResult Res1 = vkEnumeratePhysicalDevices(Instance->IData.Instance.Main, &DeviceCount, nullptr);
	if(Res1 != VK_SUCCESS)
	{
		AXTR_VULKAN_ERR = Res1;
		return AxtraStatus::AXTR_VULKAN_INTERNAL_ERR;
	}

	// Get Devices
	std::vector<VkPhysicalDevice> Devices(DeviceCount);
	VkResult Res2 = vkEnumeratePhysicalDevices(
		Instance->IData.Instance.Main,
		&DeviceCount,
		Devices.data()
	);
	if(Res2 != VK_SUCCESS)
	{
		AXTR_VULKAN_ERR = Res1;
		return AxtraStatus::AXTR_VULKAN_INTERNAL_ERR;
	}
	
	for(const auto& Device : Devices){

		AXTR_PhysicalDevice PhysicalDevice{};

		PhysicalDevice.Handle = Device;

		vkGetPhysicalDeviceProperties(Device, &PhysicalDevice.Properties);
		vkGetPhysicalDeviceFeatures(Device, &PhysicalDevice.Features);
		vkGetPhysicalDeviceMemoryProperties(Device, &PhysicalDevice.MemoryProperties);

		uint32_t QueueFamilyCount = 0;
		vkGetPhysicalDeviceQueueFamilyProperties(Device, &QueueFamilyCount, nullptr);

		PhysicalDevice.QueueFamilies.resize(QueueFamilyCount);

		vkGetPhysicalDeviceQueueFamilyProperties(
			Device,
			&QueueFamilyCount,
			PhysicalDevice.QueueFamilies.data()
		);

		uint32_t ExtensionCount = 0;
		vkEnumerateDeviceExtensionProperties(Device, nullptr, &ExtensionCount, nullptr);

		PhysicalDevice.Extensions.resize(ExtensionCount);

		vkEnumerateDeviceExtensionProperties(
			Device,
			nullptr,
			&ExtensionCount,
			PhysicalDevice.Extensions.data()
		);

		Array->Devices.push_back(std::move(PhysicalDevice));
	}

	return AxtraStatus::AXTR_SUCCESS;
}