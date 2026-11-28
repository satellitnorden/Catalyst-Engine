//Header file.
#include <ProjectSettings/ProjectSettings.h>

//Third party.
#include <ThirdParty/json.hpp>

//STD.
#include <fstream>

/*
*	Utility function for reading a value from a JSON file with a default value.
*/
template <typename TYPE>
TYPE ReadValue(const nlohmann::json &JSON, const char *identifier, const TYPE default_value)
{
	return JSON.contains(identifier) ? JSON[identifier].get<TYPE>() : default_value;
}

/*
*	Reads the project settings.
*/
void ProjectSettings::Read(const char *file_path)
{
	//Read the JSON.
	nlohmann::json JSON;

	{
		//Open the file.
		std::ifstream file{ file_path };

		//Read into the JSON.
		file >> JSON;

		//Close the file.
		file.close();
	}

	//Read the developer name.
	_DeveloperName = ReadValue(JSON, "DeveloperName", std::string("UNKNOWN DEVELOPER NAME"));

	//Read the project name.
	_ProjectName = ReadValue(JSON, "ProjectName", std::string("UNKNOWN PROJECT NAME"));

	//Read the physics.
	if (JSON.contains("Physics"))
	{
		const std::string physics{ JSON["Physics"].get<std::string>() };

		if (physics == "NONE")
		{
			_Physics = Physics::NONE;
		}

		else if (physics == "JOLT")
		{
			_Physics = Physics::JOLT;
		}

		else
		{
			std::cerr << "Couldn't read physics " << physics.c_str() << "!" << std::endl;
		}
	}

	else
	{
		_Physics = Physics::NONE;
	}

	//Read whether or not to include the ONNX Runtime library.
	_IncludeONNXRuntimeLibrary = ReadValue(JSON, "IncludeONNXRuntimeLibrary", false);

	//Read whether or not to add static builds.
	_AddStaticBuilds = ReadValue(JSON, "AddStaticBuilds", false);

	//Read the script game include.
	if (JSON.contains("ScriptGameInclude"))
	{
		_ScriptGameInclude = JSON["ScriptGameInclude"].get<std::string>();
	}

	//Read the audio plugins.
	if (JSON.contains("AudioPlugins"))
	{
		for (const nlohmann::ordered_json &audio_plugin_entry : JSON["AudioPlugins"])
		{
			AudioPlugin &audio_plugin{ _AudioPlugins.emplace_back() };

			audio_plugin._Locked = audio_plugin_entry["Locked"].get<bool>();
			audio_plugin._Name = audio_plugin_entry["Name"].get<std::string>();

			audio_plugin._NameNoSpaces = audio_plugin._Name;
			audio_plugin._NameNoSpaces.erase(std::remove_if(audio_plugin._NameNoSpaces.begin(), audio_plugin._NameNoSpaces.end(), [](unsigned char x) { return std::isspace(x); }), audio_plugin._NameNoSpaces.end());

			audio_plugin._ClassName = audio_plugin._NameNoSpaces + std::string("Plugin");

			audio_plugin._DefaultDirectory = audio_plugin_entry.contains("DefaultDirectory") ? audio_plugin_entry["DefaultDirectory"].get<std::string>() : "";

			audio_plugin._MainCategory = audio_plugin_entry["MainCategory"];
			audio_plugin._SubCategory = audio_plugin_entry["SubCategory"];

			const nlohmann::ordered_json &resolution_entry{ audio_plugin_entry["Resolution"] };

			audio_plugin._Resolution._Width = resolution_entry[0].get<unsigned>();
			audio_plugin._Resolution._Height = resolution_entry[1].get<unsigned>();

			if (audio_plugin_entry.contains("EmbeddedResources"))
			{
				const nlohmann::ordered_json &embedded_resources_entry{ audio_plugin_entry["EmbeddedResources"] };

				for (const nlohmann::ordered_json &embedded_resource_entry : embedded_resources_entry)
				{
					audio_plugin._EmbeddedResources.emplace_back(embedded_resource_entry.get<std::string>());
				}
			}
		}
	}

	//Calculate the developer name with no spaces.
	_DeveloperNameNoSpaces = _DeveloperName;
	_DeveloperNameNoSpaces.erase(std::remove_if(_DeveloperNameNoSpaces.begin(), _DeveloperNameNoSpaces.end(), [](unsigned char x) { return std::isspace(x); }), _DeveloperNameNoSpaces.end());

	//Calculate the project name with no spaces.
	_ProjectNameNoSpaces = _ProjectName;
	_ProjectNameNoSpaces.erase(std::remove_if(_ProjectNameNoSpaces.begin(), _ProjectNameNoSpaces.end(), [](unsigned char x) { return std::isspace(x); }), _ProjectNameNoSpaces.end());
}