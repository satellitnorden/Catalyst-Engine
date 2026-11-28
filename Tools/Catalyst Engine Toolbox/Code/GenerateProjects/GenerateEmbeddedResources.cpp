//Header file.
#include "Core/Core.h"
#include <GenerateProjects/GenerateEmbeddedResources.h>

//Core.
#include <Core/Utilities.h>

//STD.
#include <filesystem>
#include <fstream>
#include <string>

/*
*	Generates!
*/
void GenerateEmbeddedResources::Generate(const std::vector<std::string> &embedded_resources, const char *const directory_path)
{
    //Create the directory.
    std::filesystem::create_directories(std::string(directory_path));

    //Since these are generated files, put a '.gitignore' file in there.
    {
        std::ofstream file{ std::string(directory_path) + std::string("/.gitignore") };

        file << "#Ignore everything in this directory." << std::endl;
        file << "*" << std::endl;
        file << std::endl;

        file << "#Except this file!" << std::endl;
        file << "!.gitignore" << std::endl;
        file << std::endl;

        file.close();
    }

   //Generate!
#if defined(PLATFORM_WIN64)
    GenerateWin64(embedded_resources, directory_path);
#elif defined(PLATFORM_LINUX)
    GenerateLinux(embedded_resources, directory_path);
#else
    #error "Unknown platform!"
#endif
}

#if defined(PLATFORM_WIN64)
/*
*	Generates for Win64.
*/
void GenerateEmbeddedResources::GenerateWin64(const std::vector<std::string> &embedded_resources, const char *const directory_path)
{
    //Create the "resource.h" file.
    {
        //Figure out the project file path.
        char file_path_buffer[256];
        PRINT_BUFFER(file_path_buffer, "%s\\resource.h", directory_path);

        //Open the file.
        std::ofstream file{ file_path_buffer };

        //Just a bunch of boilerplate...
        file << "//{{NO_DEPENDENCIES}}" << std::endl;
        file << "// Microsoft Visual C++ generated include file." << std::endl;
        file << "// Used by Resources.rc" << std::endl;
        file << "//" << std::endl;
        file << std::endl;

        file << "// Next default values for new objects" << std::endl;
        file << "//" << std::endl;
        file << "#ifdef APSTUDIO_INVOKED" << std::endl;
        file << "#ifndef APSTUDIO_READONLY_SYMBOLS" << std::endl;
        file << "#define _APS_NEXT_RESOURCE_VALUE        102" << std::endl;
        file << "#define _APS_NEXT_COMMAND_VALUE         40001" << std::endl;
        file << "#define _APS_NEXT_SYMED_VALUE           101" << std::endl;
        file << "#endif" << std::endl;
        file << "#endif" << std::endl;

        //Close the file.
        file.close();
    }

    //Generate the "Resources.rc" file.
    {
        //Figure out the project file path.
        char file_path_buffer[256];
        PRINT_BUFFER(file_path_buffer, "%s\\Resources.rc", directory_path);

        //Open the file.
        std::ofstream file{ file_path_buffer };

        //Just a bunch of boilerplate...
        file << "// Microsoft Visual C++ generated resource script." << std::endl;
        file << "//" << std::endl;
        file << "#include \"resource.h\"" << std::endl;
        file << std::endl;

        file << "#define APSTUDIO_READONLY_SYMBOLS" << std::endl;
        file << "/////////////////////////////////////////////////////////////////////////////" << std::endl;
        file << "//" << std::endl;
        file << "// Generated from the TEXTINCLUDE 2 resource." << std::endl;
        file << "//" << std::endl;
        file << "#include \"winres.h\"" << std::endl;
        file << std::endl;

        file << "/////////////////////////////////////////////////////////////////////////////" << std::endl;
        file << "#undef APSTUDIO_READONLY_SYMBOLS" << std::endl;
        file << std::endl;

        file << "/////////////////////////////////////////////////////////////////////////////" << std::endl;
        file << "// English (United States) resources" << std::endl;
        file << std::endl;

        file << "#if !defined(AFX_RESOURCE_DLL) || defined(AFX_TARG_ENU)" << std::endl;
        file << "LANGUAGE LANG_ENGLISH, SUBLANG_ENGLISH_US" << std::endl;
        file << std::endl;

        file << "#ifdef APSTUDIO_INVOKED" << std::endl;
        file << "/////////////////////////////////////////////////////////////////////////////" << std::endl;
        file << "//" << std::endl;
        file << "// TEXTINCLUDE" << std::endl;
        file << "//" << std::endl;
        file << std::endl;

        file << "1 TEXTINCLUDE " << std::endl;
        file << "BEGIN" << std::endl;
        file << "    \"resource.h\\0\"" << std::endl;
        file << "END" << std::endl;
        file << std::endl;

        file << "2 TEXTINCLUDE " << std::endl;
        file << "BEGIN" << std::endl;
        file << "    \"#include \"\"winres.h\"\"\\r\\n\"" << std::endl;
        file << "    \"\\0\"" << std::endl;
        file << "END" << std::endl;
        file << std::endl;

        file << "3 TEXTINCLUDE " << std::endl;
        file << "BEGIN" << std::endl;
        file << "    \"\\r\\n\"" << std::endl;
        file << "    \"\\0\"" << std::endl;
        file << "END" << std::endl;
        file << std::endl;

        file << "#endif    // APSTUDIO_INVOKED" << std::endl;
        file << std::endl;

        file << "/////////////////////////////////////////////////////////////////////////////" << std::endl;
        file << "//" << std::endl;
        file << "// RCDATA" << std::endl;
        file << "//" << std::endl;
        file << std::endl;

        file << "#endif    // English (United States) resources" << std::endl;
        file << "/////////////////////////////////////////////////////////////////////////////" << std::endl;
        file << std::endl;

        file << "#ifndef APSTUDIO_INVOKED" << std::endl;
        file << "/////////////////////////////////////////////////////////////////////////////" << std::endl;
        file << "//" << std::endl;
        file << "// Generated from the TEXTINCLUDE 3 resource." << std::endl;
        file << "//" << std::endl;
        file << std::endl;

        //Now we finally get to the actually important stuff - Adding the resources. (:
        for (size_t embedded_resource_index{ 0 }; embedded_resource_index < embedded_resources.size(); ++embedded_resource_index)
        {
            const std::string &embedded_resource{ embedded_resources[embedded_resource_index] };

            const char *identifier{ &embedded_resource[embedded_resource.length() - 1] };

            while ((*identifier) != '\\' && (*identifier) != '/')
            {
                --identifier;
            }

            ++identifier;

            std::string file_path;

            for (const char character : embedded_resource)
            {
                if (character == '\\')
                {
                    file_path += '\\';
                    file_path += '\\';
                }

                else
                {
                    file_path += character;
                }
            }

            file << identifier << " RCDATA \"" << file_path.c_str() << "\"" << std::endl;
        }

        file << "/////////////////////////////////////////////////////////////////////////////" << std::endl;
        file << "#endif    // not APSTUDIO_INVOKED" << std::endl;

        //Close the file.
        file.close();
    }
}
#endif

#if defined(PLATFORM_LINUX)
/*
*	Generates for Linux.
*/
void GenerateEmbeddedResources::GenerateLinux(const std::vector<std::string> &embedded_resources, const char *const directory_path)
{
    //Generate the embedded resources header file.
    {
        //Figure out the file path.
        char file_path[MAXIMUM_FILE_PATH_LENGTH];
        PRINT_BUFFER(file_path, "%s/EmbeddedResources.h", directory_path);

        //Open the file.
        std::ofstream file{ file_path };

        //Write to the file.
        file << "#pragma once" << std::endl;
        file << std::endl;

        file << "//Core." << std::endl;
        file << "#include <Core/Essential/CatalystEssential.h>" << std::endl;
        file << std::endl;

        file << "/*" << std::endl;
        file << "*\tEmbedded resource class definition." << std::endl;
        file << "*/" << std::endl;
        file << "class EmbeddedResource final" << std::endl;
        file << "{" << std::endl;
        file << std::endl;
        file << "public:" << std::endl;
        file << std::endl;
        file << "\t//The data." << std::endl;
        file << "\tconst byte *RESTRICT _Data;" << std::endl;
        file << std::endl;
        file << "\t//The size." << std::endl;
        file << "\tuint64 _Size;" << std::endl;
        file << "};" << std::endl;
        file << std::endl;

        file << "/*" << std::endl;
        file << "*\tReturns an embedded resource with the given file path. Returns if it succeeded." << std::endl;
        file << "*/" << std::endl;
        file << "extern NO_DISCARD bool GetEmbeddedResource(const char *const RESTRICT file_path, EmbeddedResource *const RESTRICT embedded_resource);";

        //Close the file.
        file.close();
    }

    //Generate the embedded resources source file.
    {
        //Figure out the file path.
        char file_path[MAXIMUM_FILE_PATH_LENGTH];
        PRINT_BUFFER(file_path, "%s/EmbeddedResources.cpp", directory_path);

        //Open the file.
        std::ofstream file{ file_path };

        //Write to the file.
        file << "//Header file." << std::endl;
        file << "#include <Resources/EmbeddedResources.h>" << std::endl;
        file << std::endl;

        file << "//STD." << std::endl;
        file << "#include <cstring>" << std::endl;
        file << std::endl;

        file << "extern \"C\"" << std::endl;
        file << "{" << std::endl;

        for (const std::string &embedded_resource : embedded_resources)
        {
            std::string name{ embedded_resource.substr(embedded_resource.find_last_of('/') + 1) };
            std::replace_if(name.begin(), name.end(), [](char character) { return character == '.'; }, '_');

            file << "\textern const byte " << name.c_str() << "_data[];" << std::endl;
            file << "\textern const uint64 " << name.c_str() << "_size;" << std::endl;
        }

        file << "}" << std::endl;
        file << std::endl;

        file << "/*" << std::endl;
        file << "*\tReturns an embedded resource with the given file path. Returns if it succeeded." << std::endl;
        file << "*/" << std::endl;
        file << "NO_DISCARD bool GetEmbeddedResource(const char *const RESTRICT file_path, EmbeddedResource *const RESTRICT embedded_resource)" << std::endl;
        file << "{" << std::endl;

        for (const std::string &embedded_resource : embedded_resources)
        {
            std::string name{ embedded_resource.substr(embedded_resource.find_last_of('/') + 1) };
            std::replace_if(name.begin(), name.end(), [](char character) { return character == '.'; }, '_');

            file << "\tif (std::strcmp(file_path, \"" << embedded_resource.c_str() << "\") == 0)" << std::endl;
            file << "\t{" << std::endl;
            file << "\t\t*embedded_resource = EmbeddedResource{ " << name.c_str() << "_data, " << name.c_str() << "_size };" << std::endl;
            file << "\t\treturn true;" << std::endl;
            file << "\t}" << std::endl;
            file << std::endl;
        }

        file << "\treturn false;" << std::endl;
        file << "}";

        //Close the file.
        file.close();
    }

    //Generate the assembly files for each embedded resource.
    for (const std::string &embedded_resource : embedded_resources)
    {
        //Figure out the name.
        std::string name{ embedded_resource.substr(embedded_resource.find_last_of('/') + 1) };

        //Replace '.' with '_'.
        std::replace_if(name.begin(), name.end(), [](char character) { return character == '.'; }, '_');

        //Figure out the file path.
        char file_path[MAXIMUM_FILE_PATH_LENGTH];
        PRINT_BUFFER(file_path, "%s/%s.S", directory_path, name.c_str());

        //Open the file.
        std::ofstream file{ file_path };

        file << ".global " << name.c_str() << "_data" << std::endl;
        file << ".global " << name.c_str() << "_size" << std::endl;
        file << std::endl;

        file << ".section .rodata" << std::endl;
        file << name.c_str() << "_data:" << std::endl;
        file << "\t.incbin \"" << embedded_resource.c_str() << "\"" << std::endl;
        file << name.c_str() << "_end:" << std::endl;
        file << std::endl;

        file << name.c_str() << "_size:" << std::endl;
        file << "\t.quad " << name.c_str() << "_end - " << name.c_str() << "_data";

        //Close the file.
        file.close();
    }
}
#endif