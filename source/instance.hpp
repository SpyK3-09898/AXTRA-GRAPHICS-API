
#pragma once

#include "Axtra/status.hpp"
#include "axtra-pdata.hpp"
#include "axtra-qdata.hpp"
#include "Axtra/macros.hpp"
#include "Axtra/axtr-err.hpp"
#include "Axtra/axtr-data.hpp"
#include "context.hpp"

#include <cstdint>
#include <filesystem>
#include <stdexcept>
#include <unordered_map>

/*
	- AXTRA SWIFT SHADER ENABLED -
*/
inline class {
	friend class AXTR_Instance;
	friend AxtraStatus AXTR_createInstance(AXTR_Instance* Instance); 
	private:
		bool Value=false;
} AXTR_SwiftShaderEnabled;

/*
	- AXTRA INSTANCE -
	Main Instance
*/
class AXTR_Instance{

	private:

		AXTR_InternalData IData;
		AXTR_PhysicalDevice Device = AXTR_NULL_OBJ;

		std::unordered_map<uint8_t, AXTR_GraphicContext> Contexts;

		bool Initialized=false;
		bool DeviceDefined=false;

		friend AxtraStatus AXTR_createInstance(AXTR_Instance* Instance);
		friend AxtraStatus AXTR_getPhysicalDevices(AXTR_Instance* Instance, AXTR_PhysicalDeviceArray* Array);
	public:

		void setContext(AXTR_GraphicContext& Context, uint8_t Id)
		{
			if(Contexts.find(Id) != Contexts.end())
			{
				AXTR_LAST_STATUS = AxtraStatus::CONTEXT_ALR_DEFINED;
				return;
			}
			Contexts[Id] = Context;
		}

		AXTR_GraphicContext* getContext(uint8_t Id){
			if(Contexts.find(Id) == Contexts.end())
				return AXTR_NULL_POINTER;
			return &Contexts[Id];
		}

		void setDevice(AXTR_PhysicalDevice* Dev){

			if(Dev == AXTR_NULL_POINTER)
			{
				AXTR_LAST_STATUS = AxtraStatus::DEVICE_IS_NULL;
				return;
			}

			if(DeviceDefined)
			{
				AXTR_LAST_STATUS = AxtraStatus::DEVICE_ALR_DEFINED;
				return;
			}
			Device = *Dev;
			DeviceDefined=true;
		}

		void setQueues(AXTR_QueueDependencies& Dependencies){

			// Get Queue Families

			uint32_t QueueFamilyCount=0;
			vkGetPhysicalDeviceQueueFamilyProperties(
				Device.Handle,
				&QueueFamilyCount,
				nullptr
			);

			std::vector<VkQueueFamilyProperties> QueueFamilies(QueueFamilyCount);
			vkGetPhysicalDeviceQueueFamilyProperties(
				Device.Handle,
				&QueueFamilyCount,
				QueueFamilies.data()
			);

			// Get Required And Optional Flags
			VkQueueFlags RequiredFlags = 0;
			std::vector<uint32_t> SelectedQueueFamilies;
			for (const auto& Dep : Dependencies.Required)
				RequiredFlags |= static_cast<VkQueueFlags>(Dep);
			
			VkQueueFlags OptionalFlags = 0;
			for (const auto& Dep : Dependencies.Optional)
				OptionalFlags |= static_cast<VkQueueFlags>(Dep);

			VkQueueFlags FoundFlags = 0;
			for(uint32_t i=0; i<QueueFamilyCount; i++)
			{
				const auto& Family = QueueFamilies[i];
			
				VkQueueFlags SuppFlags = Family.queueFlags;
				VkQueueFlags MatchReq  = SuppFlags & RequiredFlags;

				FoundFlags |= MatchReq;
				if (MatchReq || (SuppFlags & OptionalFlags))
					SelectedQueueFamilies.push_back(i);
			}

			if ((FoundFlags & RequiredFlags) != RequiredFlags)
			{
				AXTR_LAST_STATUS = AxtraStatus::DOESNT_HAVE_FQUEUES_WITH_DEPENDENCIES;
				return;
			}
		}
};

/*
	- AXTRA CREATE INSTANCE -
	Create A Vulkan Instance
*/
inline AxtraStatus AXTR_createInstance(AXTR_Instance* Instance){

	#ifndef AXTRA_IMPL
		throw std::runtime_error("Cannot Find Axtra Implementation(Define Macro: 'AXTRA_IMPL' In Main File).");
		exit(1);
	#endif

	if(!AXTR_SwiftShaderEnabled.Value)
	{
		#ifdef AXTRA_RELATIVE_PATH

			std::filesystem::path SwiftPath(AXTRA_RELATIVE_PATH);
			SwiftPath = SwiftPath / "external/lib/Swift";

			// Complete Path Based On System
			#if defined(_WIN32)
			#if defined(_M_ARM64)
				SwiftPath /= "Win/arm64/vk_swiftshader.dll";
			#elif defined(_M_X64) || defined(__x86_64__)
				SwiftPath /= "Win/x86_64/vk_swiftshader.dll";
			#else
				#error "Unsupported Windows architecture"
			#endif
			#elif defined(__APPLE__)
			#if defined(__arm64__) || defined(__aarch64__)
				SwiftPath /= "MacOS/arm64/libvk_swiftshader.dylib";
			#elif defined(__x86_64__)
				SwiftPath /= "MacOS/x86_64/libvk_swiftshader.dylib";
			#else
				#error "Unsupported macOS architecture"
			#endif
			#elif defined(__linux__)
				SwiftPath /= "Linux/libvk_swiftshader.so";
			#else
				#error "Unsupported operating system"
			#endif

			if(std::filesystem::exists(SwiftPath))
			{
				std::filesystem::path ManifestPath = SwiftPath.parent_path() / "vk_swiftshader_icd.json";
				if(std::filesystem::exists(ManifestPath))
				{
					std::string Manifest = std::filesystem::absolute(ManifestPath).string();
					const char* ExistingDrivers = std::getenv("VK_ADD_DRIVER_FILES");

					std::string Drivers = ExistingDrivers ? ExistingDrivers : "";
					if(Drivers.find(Manifest) == std::string::npos)
					{
						if(!Drivers.empty())
						{
							#if defined(_WIN32)
								Drivers += ";";
							#else
								Drivers += ":";
							#endif
						}

						Drivers += Manifest;
					}

					#if defined(_WIN32)
						if(_putenv_s("VK_ADD_DRIVER_FILES", Drivers.c_str()) == 0)
							AXTR_SwiftShaderEnabled.Value = true;
					#else
						if(setenv("VK_ADD_DRIVER_FILES", Drivers.c_str(), 1) == 0)
							AXTR_SwiftShaderEnabled.Value = true;
					#endif
				}
			}
		#endif
	}

	if(Instance == nullptr || Instance->Initialized)
		return AxtraStatus::AXTR_VULKAN_INTERNAL_ERR;

	VkApplicationInfo AppInfo{};

	AppInfo.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
	AppInfo.pApplicationName = "- AXTRA GRAPHICS API BACKEND -";
	AppInfo.applicationVersion = VK_MAKE_VERSION(1, 0, 0);
	AppInfo.pEngineName = "AXTRA ENGINE";
	AppInfo.engineVersion = VK_MAKE_VERSION(1, 0, 0);
	AppInfo.apiVersion = VK_API_VERSION_1_1;

	VkInstanceCreateInfo CreateInfo{};

	CreateInfo.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
	CreateInfo.pApplicationInfo = &AppInfo;

	Instance->IData.Instance.Main = AXTR_VULKAN_NULL_OBJ;
	VkResult InstanceCreateResult = vkCreateInstance(
		&CreateInfo,
		nullptr, 
		&Instance->IData.Instance.Main
	);

	if(InstanceCreateResult != VK_SUCCESS)
	{
		AXTR_VULKAN_ERR = InstanceCreateResult;
		return AxtraStatus::AXTR_VULKAN_INTERNAL_ERR;
	}

	Instance->Initialized=true;
	return AxtraStatus::AXTR_SUCCESS;
}