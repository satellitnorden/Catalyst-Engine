#pragma once

//Core.
#include <Core/Essential/CatalystEssential.h>
#include <Core/General/Time.h>

//Concurrency.
#include <Concurrency/Atomic.h>
#include <Concurrency/AtomicFlag.h>
#include <Concurrency/Thread.h>

class FreezeDetector final
{

public:

	//Constants.
	constexpr static float32 THRESHOLD{ 10.0 };

	/*
	*	Starts this freeze detector.
	*/
	FORCE_INLINE void Start() NOEXCEPT
	{
		//Set the time point.
		_TimePoint.Store(TimePoint());

		//Set up the thread.
		_Thread.SetFunctionWithArguments
		(
			[](void *const RESTRICT arguments)
			{
				static_cast<FreezeDetector *const RESTRICT>(arguments)->BackgroundUpdate();
			},
			this
		);
		_Thread.SetPriority(Thread::Priority::ABOVE_NORMAL);
	#if !defined(CATALYST_CONFIGURATION_FINAL)
		_Thread.SetName("Freeze Detector");
	#endif

		//The freeze detector is now running.
		_IsRunning.Set();

		//Launch the thread!
		_Thread.Launch();
	}

	/*
	*	Updates this freeze detector on the main thread.
	*/
	FORCE_INLINE void MainUpdate() NOEXCEPT
	{
		_TimePoint.Store(TimePoint());
	}

	/*
	*	Stops this freeze detector.
	*/
	FORCE_INLINE void Stop() NOEXCEPT
	{
		//The freeze detector is no longer running.
		_IsRunning.Clear();

		//Join the thread.
		_Thread.Join();
	}

private:

	//Denotes whether or not this freeze detector is running.
	AtomicFlag _IsRunning;

	//The time point.
	Atomic<TimePoint> _TimePoint;

	//The thread.
	Thread _Thread;

	/*
	*	Updates this freeze detector on the background thread.
	*/
	FORCE_INLINE void BackgroundUpdate() NOEXCEPT
	{
		while (_IsRunning.IsSet())
		{
			const TimePoint time_point{ _TimePoint.Load() };
			const float64 seconds_since{ time_point.GetSecondsSince() };
			ASSERT(seconds_since <= THRESHOLD, "Freeze detected!");
			Concurrency::CurrentThread::Yield();
		}
	}

};