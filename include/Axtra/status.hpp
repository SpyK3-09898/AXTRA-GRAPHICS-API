

#ifndef STATUS_HPP
#define STATUS_HPP

/*
	- AXTRA STATUS -
	Error And Result Code Satus.
*/
enum class [[nodiscard]] AxtraStatus {
	NONE = -1,
	AXTR_SUCCESS = 0,
	AXTR_VULKAN_INTERNAL_ERR = 2,

	DEVICE_ALR_DEFINED = 3,
	DOESNT_HAVE_FQUEUES_WITH_DEPENDENCIES = 4,
	CONTEXT_ALR_DEFINED = 5
};

#endif