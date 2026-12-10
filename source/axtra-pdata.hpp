

#pragma once

#include "Axtra/macros.hpp"
#include <Axtra/status.hpp>
#include <Axtra/axtr-data.hpp>

#include <vector>
#include <algorithm>
#include <string_view>
#include <initializer_list>

/*
	- AXTRA PHYSICAL DEVICE DEPENDENCIES
	Dependencies Of Physical Devices
*/
enum class PhysicalDeviceDependency{

	AXTR_DISCRETE_GPU,
	AXTR_INTEGRATED_GPU,

	AXTR_GEOMETRY_SHADER,
	AXTR_TESSELLATION_SHADER,
	AXTR_MESH_SHADER,
	AXTR_TASK_SHADER,

	AXTR_RAY_TRACING,
	AXTR_RAY_QUERY,
	AXTR_ACCELERATION_STRUCTURE,

	AXTR_DESCRIPTOR_INDEXING,
	AXTR_BUFFER_DEVICE_ADDRESS,
	AXTR_SCALAR_BLOCK_LAYOUT,

	AXTR_TIMELINE_SEMAPHORE,
	AXTR_DYNAMIC_RENDERING,
	AXTR_SYNCHRONIZATION_2,

	AXTR_SAMPLER_ANISOTROPY,
	AXTR_SAMPLE_RATE_SHADING,
	AXTR_MULTI_VIEWPORT,
	AXTR_MULTIVIEW,

	AXTR_SHADER_INT8,
	AXTR_SHADER_INT16,
	AXTR_SHADER_INT64,
	AXTR_SHADER_FLOAT16,
	AXTR_SHADER_FLOAT64,

	AXTR_SPARSE_BINDING,
	AXTR_SPARSE_RESIDENCY,
	AXTR_SPARSE_RESIDENCY_BUFFER,
	AXTR_SPARSE_RESIDENCY_IMAGE_2D,
	AXTR_SPARSE_RESIDENCY_IMAGE_3D,

	AXTR_FILL_MODE_NON_SOLID,
	AXTR_WIDE_LINES,
	AXTR_DEPTH_CLAMP,
	AXTR_DEPTH_BIAS_CLAMP,

	AXTR_STORAGE_IMAGE,
	AXTR_STORAGE_IMAGE_ATOMIC,
	AXTR_STORAGE_BUFFER_ATOMIC,

	AXTR_VARIABLE_RATE_SHADING,
	AXTR_FRAGMENT_SHADER_INTERLOCK,

	AXTR_VIDEO_DECODE,
	AXTR_VIDEO_ENCODE,

	AXTR_PROTECTED_MEMORY,
	AXTR_ROBUST_BUFFER_ACCESS_2,

	AXTR_MINIMUM_VRAM,
	AXTR_MINIMUM_IMAGE_DIMENSION,
	AXTR_MINIMUM_IMAGE_ARRAY_LAYERS,
	AXTR_MINIMUM_COMPUTE_SHARED_MEMORY,
	AXTR_MINIMUM_COMPUTE_WORK_GROUP_SIZE,
	AXTR_MINIMUM_PUSH_CONSTANT_SIZE,
	AXTR_MINIMUM_BOUND_DESCRIPTOR_SETS
};

/*
	- AXTRA PHYSICAL DEVICE DEPENDENCIES -
*/
struct PhysicalDeviceDependencies{

	private:
		std::vector<PhysicalDeviceDependency> Dependencies;

		friend class AXTR_PhysicalDeviceArray;
	public:
		// Set Dependencies
		PhysicalDeviceDependencies(std::initializer_list<PhysicalDeviceDependency> Deps){
			Dependencies = Deps;
		}
};

/*
	- AXTRA PHYSICAL DEVICE -
*/
struct AXTR_PhysicalDeviceArray;
struct AXTR_PhysicalDevice{

	friend class AXTR_PhysicalDeviceArray;
	friend class AXTR_Instance;
	friend AxtraStatus AXTR_getPhysicalDevices(AXTR_Instance* Instance, AXTR_PhysicalDeviceArray* Array);
	private:
		VkPhysicalDevice Handle;

		VkPhysicalDeviceProperties Properties{};
		VkPhysicalDeviceFeatures Features;
		VkPhysicalDeviceMemoryProperties MemoryProperties;

		std::vector<VkQueueFamilyProperties> QueueFamilies;
		std::vector<VkExtensionProperties> Extensions;

		uint8_t Status;
		bool StatusDefined=false;
	public:
		/*  
			- AXTRA GET STATUS
			Return The GPU Status
		*/
		uint8_t get_status(){

			if(!StatusDefined)
				return -1;
			return Status;
		}
};

/*
	- AXTRA PHYSICAL DEVICE ARRAY -
	Array Of Physical devices
*/
struct AXTR_PhysicalDeviceArray{
	friend AxtraStatus AXTR_getPhysicalDevices(AXTR_Instance* Instance, AXTR_PhysicalDeviceArray* Array);
	private:
		std::vector<AXTR_PhysicalDevice>Devices;
	public: // Filter GPUs Based On Dependencies:
		void filter_dependencies(PhysicalDeviceDependencies& Dependecies){
					 
			using Dp = PhysicalDeviceDependency;
			std::erase_if(Devices, [&](const AXTR_PhysicalDevice& D){

				auto Has = [&](std::string_view Name){
					return std::ranges::any_of(D.Extensions, [&](const VkExtensionProperties& E){
						return std::string_view(E.extensionName) == Name;
					});
				};

				VkPhysicalDeviceFeatures2 F2{VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2};
				VkPhysicalDeviceVulkan11Features V11{VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_1_FEATURES};
				VkPhysicalDeviceVulkan12Features V12{VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_2_FEATURES};
				VkPhysicalDeviceVulkan13Features V13{VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_3_FEATURES};
				VkPhysicalDeviceMeshShaderFeaturesEXT Mesh{VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MESH_SHADER_FEATURES_EXT};
				VkPhysicalDeviceRayTracingPipelineFeaturesKHR RT{VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_RAY_TRACING_PIPELINE_FEATURES_KHR};
				VkPhysicalDeviceRayQueryFeaturesKHR RQ{VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_RAY_QUERY_FEATURES_KHR};
				VkPhysicalDeviceAccelerationStructureFeaturesKHR AS{VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_ACCELERATION_STRUCTURE_FEATURES_KHR};
				VkPhysicalDeviceFragmentShadingRateFeaturesKHR VRS{VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FRAGMENT_SHADING_RATE_FEATURES_KHR};
				VkPhysicalDeviceFragmentShaderInterlockFeaturesEXT IL{VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FRAGMENT_SHADER_INTERLOCK_FEATURES_EXT};
				VkPhysicalDeviceRobustness2FeaturesEXT RB2{VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_ROBUSTNESS_2_FEATURES_EXT};

				void** Tail = &F2.pNext;
				auto Link = [&](auto& S){ *Tail = &S; Tail = &S.pNext; };

				if(D.Properties.apiVersion >= VK_API_VERSION_1_1){ Link(V11); }
				if(D.Properties.apiVersion >= VK_API_VERSION_1_2){ Link(V12); }
				if(D.Properties.apiVersion >= VK_API_VERSION_1_3){ Link(V13); }
				if(Has(VK_EXT_MESH_SHADER_EXTENSION_NAME))               Link(Mesh);
				if(Has(VK_KHR_RAY_TRACING_PIPELINE_EXTENSION_NAME))      Link(RT);
				if(Has(VK_KHR_RAY_QUERY_EXTENSION_NAME))                 Link(RQ);
				if(Has(VK_KHR_ACCELERATION_STRUCTURE_EXTENSION_NAME))    Link(AS);
				if(Has(VK_KHR_FRAGMENT_SHADING_RATE_EXTENSION_NAME))     Link(VRS);
				if(Has(VK_EXT_FRAGMENT_SHADER_INTERLOCK_EXTENSION_NAME)) Link(IL);
				if(Has(VK_EXT_ROBUSTNESS_2_EXTENSION_NAME))              Link(RB2);

				vkGetPhysicalDeviceFeatures2(D.Handle, &F2);

				const VkPhysicalDeviceFeatures& F = F2.features;
				const VkPhysicalDeviceLimits& L = D.Properties.limits;

				VkDeviceSize Vram = 0;
				for(uint32_t i = 0; i < D.MemoryProperties.memoryHeapCount; i++)
					if(D.MemoryProperties.memoryHeaps[i].flags & VK_MEMORY_HEAP_DEVICE_LOCAL_BIT)
						Vram += D.MemoryProperties.memoryHeaps[i].size;

				VkQueueFlags Queues = 0;
				for(const auto& Q : D.QueueFamilies) Queues |= Q.queueFlags;

				for(auto Dep : Dependecies.Dependencies){
					bool Ok = false;

					switch(Dep){
						case Dp::AXTR_DISCRETE_GPU:   Ok = D.Properties.deviceType == VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU; break;
						case Dp::AXTR_INTEGRATED_GPU: Ok = D.Properties.deviceType == VK_PHYSICAL_DEVICE_TYPE_INTEGRATED_GPU; break;

						case Dp::AXTR_GEOMETRY_SHADER:     Ok = F.geometryShader; break;
						case Dp::AXTR_TESSELLATION_SHADER: Ok = F.tessellationShader; break;
						case Dp::AXTR_MESH_SHADER:         Ok = Mesh.meshShader; break;
						case Dp::AXTR_TASK_SHADER:         Ok = Mesh.taskShader; break;

						case Dp::AXTR_RAY_TRACING:            Ok = RT.rayTracingPipeline; break;
						case Dp::AXTR_RAY_QUERY:              Ok = RQ.rayQuery; break;
						case Dp::AXTR_ACCELERATION_STRUCTURE: Ok = AS.accelerationStructure; break;

						case Dp::AXTR_DESCRIPTOR_INDEXING:   Ok = V12.descriptorIndexing; break;
						case Dp::AXTR_BUFFER_DEVICE_ADDRESS: Ok = V12.bufferDeviceAddress; break;
						case Dp::AXTR_SCALAR_BLOCK_LAYOUT:   Ok = V12.scalarBlockLayout; break;

						case Dp::AXTR_TIMELINE_SEMAPHORE: Ok = V12.timelineSemaphore; break;
						case Dp::AXTR_DYNAMIC_RENDERING:  Ok = V13.dynamicRendering; break;
						case Dp::AXTR_SYNCHRONIZATION_2:  Ok = V13.synchronization2; break;

						case Dp::AXTR_SAMPLER_ANISOTROPY:  Ok = F.samplerAnisotropy; break;
						case Dp::AXTR_SAMPLE_RATE_SHADING: Ok = F.sampleRateShading; break;
						case Dp::AXTR_MULTI_VIEWPORT:      Ok = F.multiViewport; break;
						case Dp::AXTR_MULTIVIEW:           Ok = V11.multiview; break;

						case Dp::AXTR_SHADER_INT8:    Ok = V12.shaderInt8; break;
						case Dp::AXTR_SHADER_INT16:   Ok = F.shaderInt16; break;
						case Dp::AXTR_SHADER_INT64:   Ok = F.shaderInt64; break;
						case Dp::AXTR_SHADER_FLOAT16: Ok = V12.shaderFloat16; break;
						case Dp::AXTR_SHADER_FLOAT64: Ok = F.shaderFloat64; break;

						case Dp::AXTR_SPARSE_BINDING:            Ok = F.sparseBinding; break;
						case Dp::AXTR_SPARSE_RESIDENCY:          Ok = F.sparseResidencyBuffer || F.sparseResidencyImage2D; break;
						case Dp::AXTR_SPARSE_RESIDENCY_BUFFER:   Ok = F.sparseResidencyBuffer; break;
						case Dp::AXTR_SPARSE_RESIDENCY_IMAGE_2D: Ok = F.sparseResidencyImage2D; break;
						case Dp::AXTR_SPARSE_RESIDENCY_IMAGE_3D: Ok = F.sparseResidencyImage3D; break;

						case Dp::AXTR_FILL_MODE_NON_SOLID: Ok = F.fillModeNonSolid; break;
						case Dp::AXTR_WIDE_LINES:          Ok = F.wideLines; break;
						case Dp::AXTR_DEPTH_CLAMP:         Ok = F.depthClamp; break;
						case Dp::AXTR_DEPTH_BIAS_CLAMP:    Ok = F.depthBiasClamp; break;

						case Dp::AXTR_STORAGE_IMAGE:         Ok = L.maxPerStageDescriptorStorageImages > 0; break;
						case Dp::AXTR_STORAGE_IMAGE_ATOMIC:  Ok = F.fragmentStoresAndAtomics; break;
						case Dp::AXTR_STORAGE_BUFFER_ATOMIC: Ok = F.vertexPipelineStoresAndAtomics && F.fragmentStoresAndAtomics; break;

						case Dp::AXTR_VARIABLE_RATE_SHADING:     Ok = VRS.pipelineFragmentShadingRate; break;
						case Dp::AXTR_FRAGMENT_SHADER_INTERLOCK: Ok = IL.fragmentShaderPixelInterlock; break;

						case Dp::AXTR_VIDEO_DECODE: Ok = (Queues & VK_QUEUE_VIDEO_DECODE_BIT_KHR) != 0; break;
						case Dp::AXTR_VIDEO_ENCODE: Ok = (Queues & VK_QUEUE_VIDEO_ENCODE_BIT_KHR) != 0; break;

						case Dp::AXTR_PROTECTED_MEMORY:       Ok = V11.protectedMemory; break;
						case Dp::AXTR_ROBUST_BUFFER_ACCESS_2: Ok = RB2.robustBufferAccess2; break;

						case Dp::AXTR_MINIMUM_VRAM:                    Ok = Vram >= 4ull * 1024 * 1024 * 1024; break;
						case Dp::AXTR_MINIMUM_IMAGE_DIMENSION:         Ok = L.maxImageDimension2D >= 8192; break;
						case Dp::AXTR_MINIMUM_IMAGE_ARRAY_LAYERS:      Ok = L.maxImageArrayLayers >= 256; break;
						case Dp::AXTR_MINIMUM_COMPUTE_SHARED_MEMORY:   Ok = L.maxComputeSharedMemorySize >= 32768; break;
						case Dp::AXTR_MINIMUM_COMPUTE_WORK_GROUP_SIZE: Ok = L.maxComputeWorkGroupInvocations >= 1024; break;
						case Dp::AXTR_MINIMUM_PUSH_CONSTANT_SIZE:      Ok = L.maxPushConstantsSize >= 128; break;
						case Dp::AXTR_MINIMUM_BOUND_DESCRIPTOR_SETS:   Ok = L.maxBoundDescriptorSets >= 8; break;
					}

					if(!Ok) return true;
				}

				return false;
			});
		}

		// Return The Better GPU Avaliable
		AXTR_PhysicalDevice* get_better_status(){

			uint8_t better_status = 0;
			AXTR_PhysicalDevice* BetterDevice = AXTR_NULL_POINTER;
			for(AXTR_PhysicalDevice& Dev : Devices){

				uint8_t Status = 0;
				AXTR_PhysicalDevice* DevicePointer = &Dev;

				const auto& Properties = Dev.Properties;
				const auto& Limits = Properties.limits;
				const auto& Memory = Dev.MemoryProperties;

				VkDeviceSize LocalMemory = 0;

				for(uint32_t i = 0; i < Memory.memoryHeapCount; i++){

					if(Memory.memoryHeaps[i].flags & VK_MEMORY_HEAP_DEVICE_LOCAL_BIT)
						LocalMemory += Memory.memoryHeaps[i].size;

				}

				if(Properties.deviceType == VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU)
					Status += 5;

				Status += LocalMemory >= 16ULL * 1024 * 1024 * 1024 ? 5 :
						  LocalMemory >= 8ULL * 1024 * 1024 * 1024 ? 3 :
						  LocalMemory >= 4ULL * 1024 * 1024 * 1024 ? 1 : 0;

				Status += Limits.maxComputeSharedMemorySize >= 65536 ? 5 :
						  Limits.maxComputeSharedMemorySize >= 32768 ? 3 : 1;

				Status += Limits.maxComputeWorkGroupInvocations >= 1024 ? 5 :
						  Limits.maxComputeWorkGroupInvocations >= 512 ? 3 : 1;

				Status += Limits.maxImageDimension2D >= 16384 ? 3 :
						  Limits.maxImageDimension2D >= 8192 ? 1 : 0;

				Status += Limits.maxStorageBufferRange >= 1024ULL * 1024 * 1024 ? 3 :
						  Limits.maxStorageBufferRange >= 256ULL * 1024 * 1024 ? 1 : 0;

				Status += Limits.maxPerStageDescriptorStorageBuffers >= 32 ? 3 :
						  Limits.maxPerStageDescriptorStorageBuffers >= 16 ? 1 : 0;

				Status += Limits.maxBoundDescriptorSets >= 8 ? 1 : 0;

				Dev.Status = Status;
				Dev.StatusDefined = true;

				if(BetterDevice == AXTR_NULL_POINTER || Status > better_status){

					better_status = Status;
					BetterDevice = DevicePointer;

				}
			}

			return BetterDevice;
		}
};