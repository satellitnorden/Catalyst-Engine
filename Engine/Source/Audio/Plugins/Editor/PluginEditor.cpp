#if defined(AUDIO_PLUGIN)
//Header file.
#include <Audio/Plugins/Editor/PluginEditor.h>

//Audio.
#include <Audio/Plugins/Editor/Renderers/OpenGLPluginRenderer.h>
#include <Audio/Plugins/Editor/Renderers/SoftwarePluginRenderer.h>

//Profiling.
#include <Profiling/Profiling.h>

//Systems.
#if defined(AUDIO_PLUGIN_STANDALONE)
	#include <Systems/CatalystEngineSystem.h>
#endif
#include <Systems/ContentSystem.h>

//Audio plugin.
#include <AudioPluginGlue.Generated.h>

namespace Audio
{

	/*
	*	Initializes this plugin editor.
	*/
	void PluginEditor::Initialize(Audio::Plugin *const RESTRICT plugin) NOEXCEPT
	{
		//Initialize the content system.
		ContentSystem::Instance->Initialize();

		//Load the engine base assets.
		ContentSystem::Instance->LoadAssetCollection("../../../../Catalyst-Engine/Engine/Content/Collections/Base.cac");

		//Set the plugin.
		_Plugin = plugin;

		//Initialize the UI system.
		_UISystem.SetReferenceResolution
		(
			Vector2<float32>
			(
				static_cast<float32>(_Plugin->GetResolution()._Width),
				static_cast<float32>(_Plugin->GetResolution()._Height)
			)
		);
		_UISystem.PostInitialize();

		//Initialize the plugin.
		{
			Audio::Plugin::InitializeContext context;

#if defined(AUDIO_PLUGIN_STANDALONE)
	#if !defined(CATALYST_CONFIGURATION_FINAL)
			context._Directory = AudioPluginGlue::GetDefaultDirectory();
	#else
			CatalystPlatform::GetExecutableDirectorypath(&context._Directory);
	#endif
#else
			CatalystPlatform::GetExecutableDirectorypath(&context._Directory);
#endif

			if (USE_INTERNAL_RENDERING)
			{
				context._UISystem = &_UISystem;
			}

			else
			{
				context._UISystem = UISystem::Instance;
			}

			_Plugin->CallInitialize(context);
		}
	}

	/*
	*	Creates the editor.
	*/
	void PluginEditor::CreateEditor(void *const RESTRICT parent_window) NOEXCEPT
	{
		//Only do all of this if we're using internal rendering.
		if (USE_INTERNAL_RENDERING)
		{
			//Initialize the window.
			_Window.Initialize(_Plugin->GetResolution(), parent_window);

			//Immediately show the window in standalone builds.
#if defined(AUDIO_PLUGIN_STANDALONE)
			_Window.Show();
#endif

			//Create the renderer.
			if (OpenGLPluginRenderer::IsSupported(&_Window))
			{
				_Renderer = new OpenGLPluginRenderer();
			}
			
			else if (SoftwarePluginRenderer::IsSupported(&_Window))
			{
				_Renderer = new SoftwarePluginRenderer();
			}

			else
			{
				ASSERT(false, "Could not create a renderer!");
				_Renderer = nullptr;
			}

			//Initialize the renderer.
			_Renderer->Initialize(_Plugin->GetResolution(), &_Window);

		#if defined(AUDIO_PLUGIN_STANDALONE)
			//Register the update.
			_UpdateIdentifier = CatalystEngineSystem::Instance->RegisterUpdate
			(
				[](void *const RESTRICT arguments)
				{
					static_cast<PluginEditor *const RESTRICT>(arguments)->Update();
				},
				this,
				UpdatePhase::PRE,
				UpdatePhase::PRE,
				true,
				false
			);
		#endif
		}
	}

	/*
	*	Destroys the editor.
	*/
	void PluginEditor::DestroyEditor() NOEXCEPT
	{
		if (USE_INTERNAL_RENDERING)
		{
		#if defined(AUDIO_PLUGIN_STANDALONE)
			//De-register the update.
			CatalystEngineSystem::Instance->DeregisterUpdate(_UpdateIdentifier);
			_UpdateIdentifier = UINT64_MAXIMUM;
		#endif

			//Destroy the renderer.
			if (_Renderer)
			{
				delete _Renderer;

				_Renderer = nullptr;
			}

			//Destroy the window.
			_Window.Destroy();
		}
	}

	/*
	*	Updates this plugin editor.
	*/
	void PluginEditor::Update() NOEXCEPT
	{
		PROFILING_SCOPE("PluginEditor::Update()");

		//Prepare rendering.
		_Window.PrepareRendering();

		//Update the UI system.
		_UISystem.Update(_DeltaTimer.Update(), _Window.GetKeyboardState(), _Window.GetMouseState());

		//Render!
		_Renderer->Render(_UISystem.GetRenderCommands());

		//Finalize rendering.
		_Window.FinalizeRendering();
	}

}
#endif