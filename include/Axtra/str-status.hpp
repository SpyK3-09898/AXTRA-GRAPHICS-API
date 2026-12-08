

#ifndef STR_STATUS_HPP
#define STR_STATUS_HPP

#include "status.hpp"
#include "axtr-err.hpp"

#include <string>
#include <vulkan/vk_enum_string_helper.h>

/*
	AXTR Status
	Status Object Representation
*/
struct AXTR_Status{

	std::string Title;
	std::string Description;
	AxtraStatus Status;
};

/*
	Axtra Status To String
	Convert A Status To Object Repr
*/
inline AXTR_Status axtr_StatusToString(AxtraStatus Status){

	AXTR_Status St;
	St.Status = Status;

	switch(Status) {

		case AxtraStatus::NONE:
			St.Title = "...";
			St.Description = "...";
			break;
		case AxtraStatus::AXTR_SUCCESS:
			St.Title = "Success";
			St.Description = "Operation completed successfully.";
			break;
		case AxtraStatus::AXTR_VULKAN_INTERNAL_ERR:
			St.Title = std::string(string_VkResult(AXTR_VULKAN_ERR));
			St.Description = "BackEnd(Vulkan API) Internal Error";
			break;
	}

	return St;
}

#endif