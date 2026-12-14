#if defined(CATALYST_PLATFORM_WINDOWS) && !defined(AUDIO_PLUGIN_CLAP) && !defined(AUDIO_PLUGIN_VST3)
//Header file.
#include <Platform/Core/Main.h>

//Platform.
#include <Platform/Platforms/Windows/CatalystPlatformWindows.h>

/*
*	The main function.
*/
int32 WINAPI WinMain
(
	_In_ HINSTANCE hInstance,
	_In_ HINSTANCE hPrevInstance,
	_In_opt_ LPSTR lpCmdLine,
	_In_ int32 nCmdShow)
{
	//Set up the crash handler.
	SetUnhandledExceptionFilter(CatalystPlatformWindows::CrashHandler);

	//Set the instance/show command.
	CatalystPlatformWindows::_Instance = hInstance;

	//Signal to Windows that this application is DPI-aware.
	SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);

	//Call the game's main function.
	Platform::Main();

	//Return success!
	return 0;
}
#endif