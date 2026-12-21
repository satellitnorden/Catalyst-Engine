#pragma once

//Core.
#include <Core/Core.h>

#if defined(PLATFORM_WIN64)
//Windows.
#include <objbase.h>

//Undefine stuff from the Windows headers, as is tradition.
#undef min

//STD.
#include <string>
#include <vector>

namespace Platform
{

    //The platform name.
    constexpr const char *const NAME{ "Win64" };
    constexpr const char *const EXECUTABLE_FILE_EXTENSION{ ".exe" };

    /*
    *   Adds the Vulkan 'shaderc' libraries.
    */
    static void AddVulkanShaderCLibraries(const char *directory, std::vector<std::string> *library_includes)
    {
        library_includes->emplace_back("shaderc_shared.lib");
    }

    /*
    *   Adds the OpenGL libraries.
    */
    static void AddOpenGLLibraries(std::vector<std::string> *library_includes)
    {
        library_includes->emplace_back("opengl32.lib");
    }

    /*
    *   Adds the Assimp libraries.
    */
    static void AddAssimpLibraries(const char *directory, std::vector<std::string> *library_includes)
    {
        if (strcmp(directory, "Debug") == 0)
        {
            library_includes->emplace_back("Debug/assimp.lib");
        }
        
        else
        {
            library_includes->emplace_back("Profile/assimp.lib");
        }
    }

    /*
    *   Adds the ONNX Runtime libraries.
    */
    static void AddONNXRuntimeLibraries(std::vector<std::string> *library_includes)
    {
        library_includes->emplace_back("onnxruntime.lib");
    }

}

namespace PlatformWin64
{

    /*
    *	Generates a GUID.
    */
    static std::string GenerateGUID()
    {
        GUID guid;
        CoCreateGuid(&guid);

        char buffer[64];
        snprintf
        (
            buffer,
            sizeof(buffer),
            "{%08lX-%04hX-%04hX-%04hX-%012llX}",
            guid.Data1,
            guid.Data2,
            guid.Data3,
            (guid.Data4[0] << 8) | guid.Data4[1],
            ((unsigned long long)guid.Data4[2] << 40) |
            ((unsigned long long)guid.Data4[3] << 32) |
            ((unsigned long long)guid.Data4[4] << 24) |
            ((unsigned long long)guid.Data4[5] << 16) |
            ((unsigned long long)guid.Data4[6] << 8) |
            ((unsigned long long)guid.Data4[7])
        );

        return buffer;
    }

}
#endif