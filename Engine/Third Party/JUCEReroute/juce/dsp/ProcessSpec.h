#pragma once

//Core.
#include <Core/Essential/CatalystEssential.h>

namespace juce
{

    namespace dsp
    {

        class ProcessSpec final
        {

        public:

            //The sample rate.
            double _SampleRate;

            /*
            *   Default constructor.
            */
            FORCE_INLINE ProcessSpec(const double sample_rate, const uint32 max_block_samples, const uint32 max_channels) NOEXCEPT
                :
                _SampleRate(sample_rate)
            {

            }

        };

    }

}