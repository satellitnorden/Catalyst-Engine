#if defined(AUDIO_PLUGIN_CLAP)
#pragma once
//Audio plugin.
#include <AudioPluginGlue.Generated.h>

//Audio.
#include <Audio/Plugins/Adapters/CLAP/CLAPPlugin.h>
#include <Audio/Plugins/Adapters/CLAP/CLAPPluginData.h>

//Third party.
#include <ThirdParty/CLAP/clap.h>

/*
*	The 'get_plugin_count' function.
*/
uint32_t CLAP_ABI get_plugin_count(const struct clap_plugin_factory* factory)
{
	return 1;
}

/*
*	The 'get_plugin_descriptor' function.
*/
const clap_plugin_descriptor_t PLUGIN_DESCRIPTOR
{
	CLAP_VERSION,						//clap_version
	AudioPluginGlue::GetIdentifier(),	//id
	AudioPluginGlue::GetName(),			//name
	AudioPluginGlue::GetVendor(),		//vendor
	nullptr,							//url
	nullptr,							//manual_url
	nullptr,							//support_url
	"1.0",								//version
	"A plugin. (:",						//description
	[]()
	{
		static const char *FEATURES[4];

		switch (AudioPluginGlue::GetMainCategory())
		{
			case Audio::Plugin::MainCategory::NONE:
			{
				ASSERT(false, "Plugin needs a main category!");

				break;
			}

			case Audio::Plugin::MainCategory::AUDIO_EFFECT:
			{
				FEATURES[0] = CLAP_PLUGIN_FEATURE_AUDIO_EFFECT;

				break;
			}

			case Audio::Plugin::MainCategory::INSTRUMENT:
			{
				FEATURES[0] = CLAP_PLUGIN_FEATURE_INSTRUMENT;

				break;
			}

			default:
			{
				ASSERT(false, "Invalid case!");

				break;
			}
		}

		switch (AudioPluginGlue::GetSubCategory())
		{
			case Audio::Plugin::SubCategory::NONE:
			{
				ASSERT(false, "Plugin needs a sub category!");

				break;
			}

			case Audio::Plugin::SubCategory::COMPRESSOR:
			{
				FEATURES[1] = CLAP_PLUGIN_FEATURE_COMPRESSOR;

				break;
			}

			case Audio::Plugin::SubCategory::DELAY:
			{
				FEATURES[1] = CLAP_PLUGIN_FEATURE_DELAY;

				break;
			}

			case Audio::Plugin::SubCategory::DISTORTION:
			{
				FEATURES[1] = CLAP_PLUGIN_FEATURE_DISTORTION;

				break;
			}

			case Audio::Plugin::SubCategory::EQUALIZER:
			{
				FEATURES[1] = CLAP_PLUGIN_FEATURE_EQUALIZER;

				break;
			}

			case Audio::Plugin::SubCategory::GATE:
			{
				FEATURES[1] = CLAP_PLUGIN_FEATURE_GATE;

				break;
			}

			case Audio::Plugin::SubCategory::PITCH_SHIFT:
			{
				FEATURES[1] = CLAP_PLUGIN_FEATURE_PITCH_SHIFTER;

				break;
			}

			case Audio::Plugin::SubCategory::SAMPLER:
			{
				FEATURES[1] = CLAP_PLUGIN_FEATURE_SAMPLER;

				break;
			}

			case Audio::Plugin::SubCategory::SYNTHESIZER:
			{
				FEATURES[1] = CLAP_PLUGIN_FEATURE_SYNTHESIZER;

				break;
			}

			case Audio::Plugin::SubCategory::TREMOLO:
			{
				FEATURES[1] = CLAP_PLUGIN_FEATURE_TREMOLO;

				break;
			}

			case Audio::Plugin::SubCategory::UTILITY:
			{
				FEATURES[1] = CLAP_PLUGIN_FEATURE_UTILITY;

				break;
			}

			default:
			{
				ASSERT(false, "Invalid case!");

				break;
			}
		}

		FEATURES[2] = CLAP_PLUGIN_FEATURE_STEREO;

		FEATURES[3] = nullptr;

		return FEATURES;
	}()//features
};

const clap_plugin_descriptor_t *CLAP_ABI get_plugin_descriptor(const struct clap_plugin_factory *factory, uint32_t index)
{
	if (index != 0)
	{
		return nullptr;
	}

	return &PLUGIN_DESCRIPTOR;
}

/*
*	The 'create_plugin' function.
*/
const clap_plugin_t *CLAP_ABI create_plugin(const struct clap_plugin_factory *factory, const clap_host_t *host, const char *plugin_id)
{
	if (std::strcmp(plugin_id, PLUGIN_DESCRIPTOR.id) != 0)
	{
		return nullptr;
	}

	clap_plugin_t *const plugin = new clap_plugin_t();

	plugin->desc = &PLUGIN_DESCRIPTOR;
	plugin->plugin_data = new CLAPPluginData(AudioPluginGlue::Create(), host);
	plugin->init = CLAPPlugin::init;
	plugin->destroy = CLAPPlugin::destroy;
	plugin->activate = CLAPPlugin::activate;
	plugin->deactivate = [](const struct clap_plugin *plugin)
	{

	};
	plugin->start_processing = [](const struct clap_plugin *plugin)
	{
		return true;
	};
	plugin->stop_processing = [](const struct clap_plugin *plugin)
	{

	};
	plugin->reset = [](const struct clap_plugin *plugin)
	{

	};
	plugin->process = CLAPPlugin::process;
	plugin->get_extension = CLAPPlugin::get_extension;
	plugin->on_main_thread = [](const struct clap_plugin* plugin)
	{

	};

	return plugin;
}

//The plugin factory.
const clap_plugin_factory PLUGIN_FACTORY
{
	get_plugin_count,
	get_plugin_descriptor,
	create_plugin
};
#endif