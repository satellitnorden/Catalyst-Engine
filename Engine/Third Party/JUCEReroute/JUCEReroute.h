#pragma once

//Core.
#include <Core/Essential/CatalystEssential.h>
#include <Core/Containers/DynamicArray.h>

//Audio.
#include <Audio/Core/AudioProcessContext.h>

//Math.
#include <Math/Core/BaseMath.h>

//Third party.
#include <JUCEReroute/juce/dsp/LinkwitzRileyFilter.h>
#include <JUCEReroute/juce/dsp/ProcessSpec.h>

/*
*   Custom implementations for JUCE things PitchShift.h/cpp relies on. (:
*/
namespace juce
{
    
    using uint32 = uint32;

    template <typename TYPE>
    TYPE jlimit(TYPE lower, TYPE upper, TYPE value)
    {
        return BaseMath::Clamp<TYPE>(value, lower, upper);
    }

    template <typename TYPE>
    TYPE jmin(TYPE first, TYPE second)
    {
        return BaseMath::Minimum<TYPE>(first, second);
    }

    template <typename TYPE>
    TYPE exactlyEqual(TYPE first, TYPE second)
    {
        return first == second;
    }

    template <typename TYPE>
    class AudioBuffer final
    {

    public:

        AudioBuffer
        (
            const AudioProcessContext &context,
            const DynamicArray<DynamicArray<float32>> &inputs,
            DynamicArray<DynamicArray<float32>> *const RESTRICT outputs,
            const uint8 number_of_channels,
            const uint32 number_of_samples
        ) NOEXCEPT
            :
            _Context(context),
            _Inputs(inputs),
            _Outputs(outputs),
            _NumberOfChannels(number_of_channels),
            _NumberOfSamples(number_of_samples)
        {

        }

        int getNumChannels() const NOEXCEPT
        {
            return static_cast<int>(_NumberOfChannels);
        }

        int getNumSamples() const NOEXCEPT
        {
            return static_cast<int>(_NumberOfSamples);
        }

        TYPE *getWritePointer(const int channel_index)
        {
            return _Outputs->At(channel_index).Data();
        }

    private:

        const AudioProcessContext &_Context;
        const DynamicArray<DynamicArray<float32>> &_Inputs;
        DynamicArray<DynamicArray<float32>> *const RESTRICT _Outputs;
        const uint8 _NumberOfChannels;
        const uint32 _NumberOfSamples;

    };
    
    template <typename TYPE>
    class LinearSmoothedValue final
    {

    public:

        void setTargetValue(const TYPE value)
        {
            _TargetValue = value;
        }

        void reset(const double sample_rate, const double blend_time)
        {
            _SampleRate = sample_rate;
            _BlendTime = blend_time;
        }

        void setCurrentAndTargetValue(const TYPE value)
        {
            _CurrentValue = _TargetValue = value;
        }

        TYPE getNextValue() NOEXCEPT
        {
            return _TargetValue;
        }

        bool isSmoothing() const NOEXCEPT
        {
            return false;
        }

    private:

        double _SampleRate;
        double _BlendTime;
        TYPE _CurrentValue{ static_cast<TYPE>(0) };
        TYPE _TargetValue{ static_cast<TYPE>(0) };

    };
    
    template <typename TYPE>
    int roundToInt(const TYPE value)
    {
        return BaseMath::Round<int>(value);
    }

    template <typename TYPE>
    class MathConstants final
    {

    public:
        
        constexpr static TYPE pi{ static_cast<TYPE>(BaseMathConstants::PI) };

    };

}