#pragma once

//Core.
#include <Core/Essential/CatalystEssential.h>
#include <Core/General/DynamicString.h>

//Audio.
#include <Audio/Plugins/Core/Plugin.h>

//UI.
#include <UI/Core/Style.h>
#include <UI/Core/Widget.h>

namespace UI
{

	/*
	*	Switch widget.
	*/
	class SwitchWidget final : public UI::Widget
	{

	public:

		//Type aliases.
		using OnValueChangedCallback = void(*)(UI::Scene *const RESTRICT scene, const bool new_value);

		/*
		*	Default constructor.
		*/
		SwitchWidget() NOEXCEPT;

		/*
		*	Callback for when the parent is available.
		*/
		void OnParentAvailable() NOEXCEPT override;

		/*
		*	Returns the number of clickable interfaces.
		*/
		FORCE_INLINE NO_DISCARD uint64 GetNumberOfClickableInterfaces() NOEXCEPT override
		{
			return 1;
		}

		/*
		*	Returns the clickable interface at the given index..
		*/
		FORCE_INLINE NO_DISCARD UI::ClickableInterface *const RESTRICT GetClickableInterface(const uint64 index) NOEXCEPT override
		{
			return &_ClickableInterface;
		}

		/*
		*	Sets the value.
		*/
		FORCE_INLINE SwitchWidget *const RESTRICT SetValue(const bool value) NOEXCEPT
		{
			_Value = value;
			return this;
		}

		/*
		*	Sets the text.
		*/
		FORCE_INLINE SwitchWidget *const RESTRICT SetText(const char *const RESTRICT text) NOEXCEPT
		{
			_Text = text;
			return this;
		}

		/*
		*	Sets the text scale.
		*/
		FORCE_INLINE SwitchWidget *const RESTRICT SetTextScale(const float32 value) NOEXCEPT
		{
			_TextScale = value;
			return this;
		}

		/*
		*	Sets the on value changed callback.
		*/
		FORCE_INLINE SwitchWidget *const RESTRICT SetOnValueChangedCallback(const OnValueChangedCallback callback) NOEXCEPT
		{
			_OnValueChangedCallback = callback;
			return this;
		}

		/*
		*	Sets an audio plugin/parameter index pair that this widget will pull data from.
		*/
		FORCE_INLINE NO_DISCARD SwitchWidget *const RESTRICT SetAudioPluginParameter(Audio::Plugin *const RESTRICT plugin, const uint64 parameter_index) NOEXCEPT
		{
			_AudioPlugin = plugin;
			_AudioPluginParameterIndex = parameter_index;

			return this;
		}

		/*
		*	Sets the texture indices.
		*/
		FORCE_INLINE NO_DISCARD SwitchWidget *const RESTRICT SetTextureIndices(const StaticArray<uint32, 2> &value) NOEXCEPT
		{
			_HasTextureIndices = true;
			_TextureIndices = value;

			return this;
		}

		/*
		*	Sets the radius fraction.
		*/
		FORCE_INLINE NO_DISCARD SwitchWidget *const RESTRICT SetRadiusFraction(const float32 value) NOEXCEPT
		{
			_RadiusFraction = value;

			return this;
		}

		/*
		*	Sets whether or not to render the text above.
		*/
		FORCE_INLINE NO_DISCARD SwitchWidget *const RESTRICT SetRenderTextAbove(const bool value) NOEXCEPT
		{
			_RenderTextAbove = value;

			return this;
		}

		/*
		*	Renders this widget.
		*/
		void Render(const UI::RenderContext &context) NOEXCEPT override;

	private:

		//The clickable interface.
		UI::ClickableInterface _ClickableInterface;

		//The style.
		UI::Style _Style;

		//The value.
		bool _Value{ false };

		//The text.
		DynamicString _Text;

		//The text scale.
		float32 _TextScale;

		//The on value changed callback.
		OnValueChangedCallback _OnValueChangedCallback{ nullptr };

		//The audio plugin.
		Audio::Plugin *RESTRICT _AudioPlugin{ nullptr };

		//The audio plugin parameter index.
		uint64 _AudioPluginParameterIndex{ UINT64_MAXIMUM };

		//Denotes whether or not this widget has texture indices.
		bool _HasTextureIndices{ false };

		//The texture indices.
		StaticArray<uint32, 2> _TextureIndices;

		//The radius fraction.
		float32 _RadiusFraction{ 1.0f };

		//Denotes whether or not to render the text above.
		bool _RenderTextAbove{ true };

		/*
		*	The on end press callback.
		*/
		void OnEndPress() NOEXCEPT;

		/*
		*	Returns the above text bounding box.
		*/
		NO_DISCARD AxisAlignedBoundingBox2D GetAboveTextBoundingBox() const NOEXCEPT;

		/*
		*	Returns the below text bounding box.
		*/
		NO_DISCARD AxisAlignedBoundingBox2D GetBelowTextBoundingBox() const NOEXCEPT;

		/*
		*	Returns the switch bounding box.
		*/
		NO_DISCARD AxisAlignedBoundingBox2D GetSwitchBoundingBox() const NOEXCEPT;

		/*
		*	Returns the off color for the given state.
		*/
		NO_DISCARD Vector4<float32> GetOffColor(const UI::ClickableInterface::State state) NOEXCEPT;

		/*
		*	Returns the on color for the given state.
		*/
		NO_DISCARD Vector4<float32> GetOnColor(const UI::ClickableInterface::State state) NOEXCEPT;

	};

}