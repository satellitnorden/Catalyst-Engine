#if defined(CATALYST_HAS_VULKAN)
//Header file.
#include <Rendering/Abstraction/Vulkan/VulkanCubeMapTexture.h>

//Vulkan.
#include <Rendering/Abstraction/Vulkan/VulkanInterface.h>
#include <Rendering/Abstraction/Vulkan/VulkanLogicalDevice.h>
#include <Rendering/Abstraction/Vulkan/VulkanPhysicalDevice.h>
#include <Rendering/Abstraction/Vulkan/VulkanUtilities.h>

/*
*	Initializes this texture.
*/
void VulkanCubeMapTexture::Initialize(const DynamicArray<DynamicArray<float32>> &data, const uint32 width, const uint32 height) NOEXCEPT
{
	//Set the format.
	_VulkanFormat = VK_FORMAT_R32G32B32A32_SFLOAT;

	//Set the image layout.
	_VulkanImageLayout = VK_IMAGE_LAYOUT_GENERAL;

	//Set the extent.
	_Extent = VkExtent3D(width, height, 1);

	//Create this Vulkan image.
	VkImageCreateInfo image_info = { VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO };

	image_info.flags = VK_IMAGE_CREATE_CUBE_COMPATIBLE_BIT;
	image_info.imageType = VkImageType::VK_IMAGE_TYPE_2D;
	image_info.format = VK_FORMAT_R32G32B32A32_SFLOAT;
	image_info.extent.width = width;
	image_info.extent.height = height;
	image_info.extent.depth = 1;
	image_info.mipLevels = static_cast<uint32>(data.Size());
	image_info.arrayLayers = 6;
	image_info.samples = VkSampleCountFlagBits::VK_SAMPLE_COUNT_1_BIT;
	image_info.tiling = VK_IMAGE_TILING_OPTIMAL;
	image_info.usage = VK_IMAGE_USAGE_TRANSFER_DST_BIT | VK_IMAGE_USAGE_SAMPLED_BIT | VK_IMAGE_USAGE_INPUT_ATTACHMENT_BIT | VK_IMAGE_USAGE_STORAGE_BIT;

	VmaAllocationCreateInfo allocation_info = { };

	allocation_info.flags = 0;
	allocation_info.usage = VmaMemoryUsage::VMA_MEMORY_USAGE_AUTO_PREFER_DEVICE;

	VULKAN_CALL(vmaCreateImage(VULKAN_MEMORY_ALLOCATOR, &image_info, &allocation_info, &_VulkanImage, &_Allocation, nullptr));

	//Transition the Vulkan image to the correct layout for writing.
	VulkanUtilities::TransitionImageToLayout(VK_ACCESS_NONE, VK_ACCESS_TRANSFER_WRITE_BIT, VK_IMAGE_ASPECT_COLOR_BIT, VK_IMAGE_LAYOUT_UNDEFINED, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, static_cast<uint32>(data.Size()), 6, VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT, VK_PIPELINE_STAGE_TRANSFER_BIT, _VulkanImage);

	//Calculate the image size.
	VkDeviceSize image_size{ 0 };

	for (uint64 i{ 0 }; i < data.Size(); ++i)
	{
		image_size += (width >> i) * (height >> i) * 4 * sizeof(float32) * 6;
	}

	//Set up the staging buffer.
	VkBuffer staging_buffer;
	VmaAllocation staging_allocation;

	//Create the staging buffer.
	{
		VkBufferCreateInfo buffer_info = { VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO };
		buffer_info.size = image_size;
		buffer_info.usage = VK_BUFFER_USAGE_TRANSFER_SRC_BIT;

		VmaAllocationCreateInfo allocation_info = { };
		allocation_info.flags |= VmaAllocationCreateFlagBits::VMA_ALLOCATION_CREATE_HOST_ACCESS_SEQUENTIAL_WRITE_BIT;
		allocation_info.usage = VmaMemoryUsage::VMA_MEMORY_USAGE_AUTO;

		VULKAN_CALL(vmaCreateBuffer(VULKAN_MEMORY_ALLOCATOR, &buffer_info, &allocation_info, &staging_buffer, &staging_allocation, nullptr));
	}

	//Copy the data into the staging buffer.
	void *mapped_memory;
	VULKAN_CALL(vmaMapMemory(VULKAN_MEMORY_ALLOCATOR, staging_allocation, &mapped_memory));

	VkDeviceSize current_offset{ 0 };

	for (uint64 i{ 0 }; i < data.Size(); ++i)
	{
		const VkDeviceSize mip_size{ (width >> i) * (height >> i) * 4 * sizeof(float32) * 6 };
		Memory::Copy(static_cast<byte*>(mapped_memory) + current_offset, data[i].Data(), mip_size);

		current_offset += mip_size;
	}

	vmaUnmapMemory(VULKAN_MEMORY_ALLOCATOR, staging_allocation);

	//Copy the buffer to the Vulkan image.
	VulkanUtilities::CopyBufferToImage(staging_buffer, _VulkanImage, static_cast<uint32>(data.Size()), 6, width, height, 1, 4, sizeof(float32), 1);

	//Transition the Vulkan image to the correct layout for reading.
	VulkanUtilities::TransitionImageToLayout(VK_ACCESS_TRANSFER_WRITE_BIT, VK_ACCESS_NONE, VK_IMAGE_ASPECT_COLOR_BIT, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, VK_IMAGE_LAYOUT_GENERAL, static_cast<uint32>(data.Size()), 6, VK_PIPELINE_STAGE_TRANSFER_BIT, VK_PIPELINE_STAGE_BOTTOM_OF_PIPE_BIT, _VulkanImage);

	//Create the image view.
	VulkanUtilities::CreateVulkanImageView(_VulkanImage, VK_IMAGE_VIEW_TYPE_CUBE, VK_FORMAT_R32G32B32A32_SFLOAT, VK_IMAGE_ASPECT_COLOR_BIT, static_cast<uint32>(data.Size()), 6, _VulkanImageView);

	//Destroy the staging buffer.
	vmaDestroyBuffer(VULKAN_MEMORY_ALLOCATOR, staging_buffer, staging_allocation);
}

/*
*	Releases this texture.
*/
void VulkanCubeMapTexture::Release() NOEXCEPT
{
	//Destroy the Vulkan image view.
	vkDestroyImageView(VulkanInterface::Instance->GetLogicalDevice().Get(), _VulkanImageView, nullptr);

	//Destroy the Vulkan image.
	vmaDestroyImage(VULKAN_MEMORY_ALLOCATOR, _VulkanImage, _Allocation);
}
#endif