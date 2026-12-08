#pragma once

//Core.
#include <Core/Essential/CatalystEssential.h>
#include <Core/Containers/StaticArray.h>

//Audio.
#include <Audio/Biquad.h>

//Third party.
#include <JUCEReroute/juce/dsp/ProcessSpec.h>

namespace juce
{

    namespace dsp
    {

        enum LinkwitzRileyFilterType
        {
            NONE,

            lowpass,
            highpass,
            allpass
        };

        template <typename TYPE>
        class LinkwitzRileyFilter final
        {

        public:

            void setCutoffFrequency(const TYPE value)
            {
                _CutoffFrequency = value;

                Initialize();
            }

            void prepare(const ProcessSpec &spec)
            {
                _SampleRate = static_cast<float32>(spec._SampleRate);

                Initialize();
            }

            void setType(const LinkwitzRileyFilterType value)
            {
                _Type = value;

                Initialize();
            }

            TYPE processSample(const int channel, TYPE sample) NOEXCEPT
            {
                if (!IsValid())
                {
                    return sample;
                }
                
                Biquad &biquad{ _Biquads[channel] };

                float32 output{ sample };
                biquad.Process(&sample, &sample, 1);

                return sample;
            }

        private:

            float32 _SampleRate{ 0.0f };
            LinkwitzRileyFilterType _Type{ LinkwitzRileyFilterType::NONE };
            TYPE _CutoffFrequency{ static_cast<TYPE>(0) };
            StaticArray<Biquad, 2> _Biquads;

            FORCE_INLINE NO_DISCARD bool IsValid() const NOEXCEPT
            {
                if (_SampleRate == 0.0f)
                {
                    return false;
                }

                switch (_Type)
                {
                    case LinkwitzRileyFilterType::NONE:
                    {
                        return false;
                    }

                    case LinkwitzRileyFilterType::lowpass:
                    {
                        return _CutoffFrequency != static_cast<TYPE>(0);
                    }

                    case LinkwitzRileyFilterType::highpass:
                    {
                        return _CutoffFrequency != static_cast<TYPE>(0);
                    }

                    case LinkwitzRileyFilterType::allpass:
                    {
                        return false;
                    }

                    default:
                    {
                        ASSERT(false, "Invalid case!");

                        return false;
                    }
                }
            }

            FORCE_INLINE void Initialize() NOEXCEPT
            {
                if (!IsValid())
                {
                    return;
                }

                switch (_Type)
                {
                    case LinkwitzRileyFilterType::NONE:
                    {
                        //Nothing to do here. (:

                        break;
                    }

                    case LinkwitzRileyFilterType::lowpass:
                    {
                        for (Biquad &biquad : _Biquads)
                        {
                            biquad.InitializeLowPass(_CutoffFrequency, 1.0f, _SampleRate);
                        }

                        break;
                    }

                    case LinkwitzRileyFilterType::highpass:
                    {
                        for (Biquad &biquad : _Biquads)
                        {
                            biquad.InitializeHighPass(_CutoffFrequency, 1.0f, _SampleRate);
                        }

                        break;
                    }

                    case LinkwitzRileyFilterType::allpass:
                    {
                        //TODO!

                        break;
                    }

                    default:
                    {
                        ASSERT(false, "Invalid case!");

                        break;
                    }
                }
            }

        };

    }

}