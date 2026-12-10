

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
			St.Description = "Operation Completed Successfully.";
			break;
		case AxtraStatus::AXTR_VULKAN_INTERNAL_ERR:
			St.Title = std::string(string_VkResult(AXTR_VULKAN_ERR));
			St.Description = "BackEnd(Vulkan API) Internal Error";
			break;
		case AxtraStatus::DEVICE_ALR_DEFINED:
			St.Title = "Graphic Device Already Defined";
			St.Description = "Instance Already Have A Graphic Device";
			break; 
		case AxtraStatus::DOESNT_HAVE_FQUEUES_WITH_DEPENDENCIES:
			St.Title = "Doesn't Have Family Queues Whit Required Dependencies";
			St.Description = "Cannot Find Family Queues Whit User Required Expecifications";
			break;
		case AxtraStatus::CONTEXT_ALR_DEFINED:
			St.Title = "Graphic Context Already Defined";
			St.Description = "Instance Already Have A AXTR-Context With This ID";
			break; 
		case AxtraStatus::DEVICE_IS_NULL:
			St.Title = "Invalid Device";
			St.Description = "Graphic Device Is A Null Pointer";
			break;
	}

	return St;
}

#endif