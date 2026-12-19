#if defined(CATALYST_HAS_VULKAN)
#pragma once

//Core.
#include <Core/Essential/CatalystEssential.h>

//Vulkan.
#include <Rendering/Abstraction/Vulkan/VulkanCore.h>

class VulkanInstance final
{

public:

	/*
	*	Returns the underlying Vulkan instance.
	*/
	const VkInstance& Get() const NOEXCEPT { return _VulkanInstance; }

	/*
	*	Initializes this Vulkan instance.
	*/
	void Initialize() NOEXCEPT;

	/*
	*	Releases this Vulkan instance.
	*/
	void Release() NOEXCEPT;

private:

	//The underlying Vulkan instance.
	VkInstance _VulkanInstance;

	/*
	*	Queries API version.
	*/
	NO_DISCARD uint32_t QueryAPIVersion() const NOEXCEPT;

	/*
	*	Creates the application info.
	*/
	void CreateApplicationInfo(VkApplicationInfo &applicationInfo) const NOEXCEPT;

	/*
	*	Creates the instance create info.
	*/
	void CreateInstanceCreateInfo(VkInstanceCreateInfo &createInstanceInfo, const VkApplicationInfo &applicationInfo) const NOEXCEPT;

};
#endif