
#ifndef AXTR_ERR_HPP
#define AXTR_ERR_HPP

#include "status.hpp"
#include <vulkan/vulkan.h>

inline auto AXTR_LAST_STATUS = AxtraStatus::NONE;
inline VkResult AXTR_VULKAN_ERR;

#endif
