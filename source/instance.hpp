
#include "Axtra/status.hpp"
#include "axtra-pdata.hpp"
#include "axtra-qdata.hpp"
#include "Axtra/macros.hpp"
#include "Axtra/axtr-err.hpp"
#include "Axtra/axtr-data.hpp"
/*
	- AXTRA INSTANCE -
	Main Instance
*/
class AXTR_Instance{

	private:

		AXTR_InternalData IData;
		AXTR_PhysicalDevice Device = AXTR_NULL_OBJ;

		bool Initialized=false;
		bool DeviceDefined=false;

		friend AxtraStatus AXTR_createInstance(AXTR_Instance* Instance);
		friend AxtraStatus AXTR_getPhysicalDevices(AXTR_Instance* Instance, AXTR_PhysicalDeviceArray* Array);
	public:

		void setDevice(AXTR_PhysicalDevice& Device){

			if(DeviceDefined)
			{
				AXTR_LAST_STATUS = AxtraStatus::DEVICE_ALR_DEFINED;
				return;
			}
			Device = Device;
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

	if(Instance == nullptr || Instance->Initialized)
		return AxtraStatus::AXTR_VULKAN_INTERNAL_ERR;

	VkApplicationInfo AppInfo{};

	AppInfo.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
	AppInfo.pApplicationName = "- AXTRA GRAPHICS API BACKEND -";
	AppInfo.applicationVersion = VK_MAKE_VERSION(1, 0, 0);
	AppInfo.pEngineName = "AXTRA ENGINE";
	AppInfo.engineVersion = VK_MAKE_VERSION(1, 0, 0);
	AppInfo.apiVersion = VK_API_VERSION_1_0;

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