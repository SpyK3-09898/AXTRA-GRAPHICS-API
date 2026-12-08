
#include <vulkan/vulkan.h>

#include <vector>
#include <algorithm>

/*
	- AXTRA QUEUE DEPENDENCIES
	Dependencies Of Queues
*/
enum class AXTR_QueueDependency {
	AXTR_QUEUE_GRAPHICS = VK_QUEUE_GRAPHICS_BIT,
	AXTR_QUEUE_COMPUTE  = VK_QUEUE_COMPUTE_BIT,
	AXTR_QUEUE_TRANSFER = VK_QUEUE_TRANSFER_BIT,
	AXTR_QUEUE_SPARSER_BINDING = VK_QUEUE_SPARSE_BINDING_BIT,
	AXTR_QUEUE_PROTECTED = VK_QUEUE_PROTECTED_BIT
};

/*
	- AXTRA QUEUES DEPENDENCIES
	Dependencies Of Queue Selection
*/
struct AXTR_QueueDependencies{

	friend class AXTR_Instance;
	private:
		std::vector<AXTR_QueueDependency> Required;
		std::vector<AXTR_QueueDependency> Optional;
	public:
		void require(AXTR_QueueDependency Dep){
			if(std::find(Required.begin(), Required.end(), Dep) == Required.end())
				Required.push_back(Dep);
		}

		void optional(AXTR_QueueDependency Dep){
			if(std::find(Optional.begin(), Optional.end(), Dep) == Optional.end())
				Optional.push_back(Dep);
		}
};