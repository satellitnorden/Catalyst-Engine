#pragma once

//Core.
#include "Core/Essential/CatalystTypes.h"
#include <Core/Essential/CatalystEssential.h>

//Audio.
#include <Audio/Effects/Core/AudioEffect.h>

//Third party.
#include <Tone3000/Tone3000PitchShift.h>

/*
*	This effect implements a pitch shift effect, and can be controlled by 'coarse' steps (integer semitones) and 'fine' steps (decimal semitones).
*/
class PitchShift final : public AudioEffect
{

public:

	//Enumeration covering all windows.
	enum class Window : uint32
	{
		TWENTY,
		THIRTY,
		FOURTY,
		SIXTY
	};

	//The coarse.
	int32 _Coarse{ 0 };

	//The fine.
	float32 _Fine{ 0.0f };

	//The window.
	Window _Window{ Window::THIRTY };

	//The tonality.
	float32 _Tonality{ 20'000.0f };

	//The mix.
	float32 _Mix{ 1.0f };

	/*
	*	Default constructor.
	*/
	FORCE_INLINE PitchShift(const bool low_latency = false) NOEXCEPT
	{
		//Prepare the pitch shift.
		_PitchShift.prepare(static_cast<double>(_SampleRate), 4'096);
	}

	/*
	*	Callback for this audio effect to process the given buffer.
	*/
	FORCE_INLINE void Process
	(
		const AudioProcessContext &context,
		const DynamicArray<DynamicArray<float32>> &inputs,
		DynamicArray<DynamicArray<float32>> *const RESTRICT outputs,
		const uint8 number_of_channels,
		const uint32 number_of_samples
	) NOEXCEPT override
	{
		//Apply the parameters.
		{
			Tone3000PitchShift::Params parameters;

			parameters.semitones = static_cast<float32>(_Coarse) + _Fine;
			parameters.tonalityHz = _Tonality;
			parameters.window = static_cast<Tone3000PitchShift::Window>(_Window);
			parameters.mix = _Mix;

			_PitchShift.setParams(parameters);

			//Conditionally enable the pitch shift.
			_PitchShift.setEnabled(parameters.semitones != 0.0f);
		}

		//Create the audio buffer.
		juce::AudioBuffer<float32> audio_buffer
		{
			context,
			inputs,
			outputs,
			number_of_channels,
			number_of_samples
		};

		//Process!
		_PitchShift.process(audio_buffer);
	}

	/*
	*	Callback for when the sample rate changed.
	*/
	FORCE_INLINE void OnSampleRateChanged() NOEXCEPT override
	{
		//Prepare the pitch shift.
		_PitchShift.setEnabled(false);
		_PitchShift.prepare(static_cast<double>(_SampleRate), 4'096);
		_PitchShift.setEnabled(true);
	}

private:

	//The pitch shift.
	Tone3000PitchShift _PitchShift;

};