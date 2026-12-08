
#pragma once

#include "Axtra/status.hpp"

#include <cstdint>

#if defined(_WIN32)
	#include <Windows.h>
#elif defined(__linux__)
	#include <X11/Xlib.h>
	#include <wayland-client.h>
#elif defined(__APPLE__)
	#include <Cocoa/Cocoa.h>
#endif

/*
	- AXTRA NATIVE WINDOW -
	Window Representation
*/
struct AXTR_NativeWindow{
	#ifdef _WIN32
		HWND Handle;
	#elif defined(__linux__)
		Display* display;
		::Window Handle;
	#elif defined(__APPLE__)
		void* Handle;
	#endif
};

/*
	- AXTRA CREATE NATIVE INSTANCE -
	Create a Intermediary Window Object 
*/
inline AXTR_NativeWindow AXTR_createNativeWindow(void* Handle, uintptr_t NativeHandle = 0){
	#ifdef _WIN32
		return AXTR_NativeWindow{static_cast<HWND>(Handle)};
	#elif defined(__linux__)
		return AXTR_NativeWindow{static_cast<Display*>(Handle), static_cast<::Window>(NativeHandle)};
	#elif defined(__APPLE__)
		return AXTR_NativeWindow{Handle};
	#endif
}

/*
	- AXTRA GRAPHIC CONTEXT - 
	Rendering Context Of Instance
*/
class AXTR_GraphicContext{

	private:
		uint8_t Id;

	public:

		// Define Window Surface Of Context
		AxtraStatus setSurface(AXTR_NativeWindow& Window){



			return AxtraStatus::AXTR_SUCCESS;
		}
};