#pragma once

//Core.
#include "Platform/Platforms/Linux/Internal/X11/X11WindowData.h"
#include <Core/Essential/CatalystEssential.h>

//Concurrency.
#include <Concurrency/ScopedLock.h>
#include <Concurrency/SpinLock.h>

//Platform.
#include <Platform/Core/WindowManager.h>
#include <Platform/Platforms/Linux/Internal/X11/X11Core.h>
#include <Platform/Platforms/Linux/Internal/Windows/WindowData.h>

//Rendering.
#include <Rendering/Abstraction/OpenGL/OpenGL.h>
#include <X11/Xlib.h>

class X11WindowManager final
{

public:

    /*
    *   Default constructor.
    */
    FORCE_INLINE X11WindowManager(SpinLock &window_data_lock, DynamicArray<WindowData *RESTRICT> &window_data) NOEXCEPT
        :
        _WindowDataLock(window_data_lock),
        _WindowData(window_data)
    {
        
    }

    /*
    *   Initializes the Wayland window manager.
    */
    FORCE_INLINE void Initialize() NOEXCEPT
    {
        //Nothing to do here. (:
    }

    /*
    *   Updates the Wayland window manager.
    */
    FORCE_INLINE void Update(const Platform::WindowHandle window) NOEXCEPT
    {
        //Poll events.
		while (XPending(_Context._Display) > 0)
		{
			XEvent event{ };
			XNextEvent(_Context._Display, &event);

			switch (event.type)
			{
				case KeyPress:
				{
					if (WindowData *const RESTRICT window_data{ FindWindowData(event.xkey.window) })
					{
						const KeySym key_symbol{ XLookupKeysym(const_cast<XKeyEvent *const RESTRICT>(&event.xkey), 0) };

						for (const Pair<KeySym, KeyboardButton> mapping : X11_KEY_CODE_MAPPINGS)
						{
							if (mapping._First == key_symbol)
							{
								window_data->_Callbacks.CallKeyboardButtonDownCallbacks(mapping._Second);

								break;
							}
						}
					}

					break;
				}

				case KeyRelease:
				{
					if (WindowData *const RESTRICT window_data{ FindWindowData(event.xkey.window) })
					{
						const KeySym key_symbol{ XLookupKeysym(const_cast<XKeyEvent *const RESTRICT>(&event.xkey), 0) };

						for (const Pair<KeySym, KeyboardButton> mapping : X11_KEY_CODE_MAPPINGS)
						{
							if (mapping._First == key_symbol)
							{
								window_data->_Callbacks.CallKeyboardButtonUpCallbacks(mapping._Second);

								break;
							}
						}
					}

					break;
				}

				case ButtonPress:
				{
					if (WindowData *const RESTRICT window_data{ FindWindowData(event.xbutton.window) })
					{
						switch (event.xbutton.button)
						{
							case Button1:
							{
								window_data->_Callbacks.CallMouseButtonDownCallbacks(MouseButton::LEFT);

								break;
							}

							case Button2:
							{
								window_data->_Callbacks.CallMouseButtonDownCallbacks(MouseButton::MIDDLE);

								break;
							}

							case Button3:
							{
								window_data->_Callbacks.CallMouseButtonDownCallbacks(MouseButton::RIGHT);

								break;
							}

							case Button4:
							{
								window_data->_Callbacks.CallMouseScrollWheelCallbacks(1);

								break;
							}

							case Button5:
							{
								window_data->_Callbacks.CallMouseScrollWheelCallbacks(-1);

								break;
							}
						}
					}

					break;
				}

				case ButtonRelease:
				{
					if (WindowData *const RESTRICT window_data{ FindWindowData(event.xbutton.window) })
					{
						switch (event.xbutton.button)
						{
							case Button1:
							{
								window_data->_Callbacks.CallMouseButtonUpCallbacks(MouseButton::LEFT);

								break;
							}

							case Button2:
							{
								window_data->_Callbacks.CallMouseButtonUpCallbacks(MouseButton::MIDDLE);

								break;
							}

							case Button3:
							{
								window_data->_Callbacks.CallMouseButtonUpCallbacks(MouseButton::RIGHT);

								break;
							}
						}
					}

					break;
				}

				case MotionNotify:
				{
					if (WindowData *const RESTRICT window_data{ FindWindowData(event.xmotion.window) })
					{
						const Vector2<float32> mouse_position
						{
							static_cast<float32>(event.xmotion.x) / static_cast<float32>(window_data->_FinalResolution._Width),
							1.0f - static_cast<float32>(event.xmotion.y) / static_cast<float32>(window_data->_FinalResolution._Height)
						};

						if (window_data->_LastMousePosition != mouse_position)
						{
							window_data->_Callbacks.CallMouseMoveCallbacks(mouse_position);
							window_data->_LastMousePosition = mouse_position;
						}
					}
					
					break;
				}

				case FocusIn:
				{
					if (WindowData *const RESTRICT window_data{ FindWindowData(event.xfocus.window) })
					{
						window_data->_Focused = true;
					}

					break;
				}

				case FocusOut:
				{
					if (WindowData *const RESTRICT window_data{ FindWindowData(event.xfocus.window) })
					{
						window_data->_Focused = false;
					}

					break;
				}

				case ClientMessage:
				{
					if (WindowData *const RESTRICT window_data{ FindWindowData(event.xclient.window) })
					{
						if (static_cast<Atom>(event.xclient.data.l[0]) == _Context._DeleteWindowAtom)
						{
							window_data->_Callbacks.CallWindowClosedCallbacks();
						}
					}

					break;
				}

				//Some events intentionally not handled.
			}
		}
    }

    /*
    *   Terminates the Wayland window manager.
    */
    FORCE_INLINE void Terminate() NOEXCEPT
    {
        //Nothing to do here. (:
    }

    /*
	*	Creates a window with the given parameters.
	*/
	NO_DISCARD Platform::WindowHandle Create(const Platform::WindowManager::CreateParameters &parameters) NOEXCEPT
	{
        //Try to initialize the context.
		if (!InitializeContext())
		{
			return Platform::INVALID_WINDOW_HANDLE;
		}

		//Determine the parent.
		Window parent{ _Context._RootWindow };

		if (parameters._Parent != Platform::INVALID_WINDOW_HANDLE)
		{
			parent = HandleToWindow(parameters._Parent);
		}

		//Create the window.
		Window window{ None };
		Any<X11WindowData::X11_OPEN_GL_CONTEXT_SIZE> open_gl_context;
		bool supports_open_gl{ false };

		//Configure the window attributes.
		XSetWindowAttributes window_attributes{ };

		window_attributes.event_mask = 	StructureNotifyMask
										| FocusChangeMask
										| KeyPressMask
										| KeyReleaseMask
										| PointerMotionMask
										| ButtonPressMask
										| ButtonReleaseMask
										| EnterWindowMask
										| LeaveWindowMask;

		if (parameters._SupportOpenGL)
		{
			window = TryCreateOpenGLWindow(parameters, parent, window_attributes, &open_gl_context);

			if (window != None)
			{
				supports_open_gl = true;
			}
		}

		if (window == None)
		{
			window = XCreateWindow
			(
				_Context._Display,
				parent,
				0,
				0,
				parameters._Resolution._Width,
				parameters._Resolution._Height,
				0,
				CopyFromParent,
				InputOutput,
				CopyFromParent,
				CWEventMask,
				&window_attributes
			);
		}

		if (window == None)
		{
			return Platform::INVALID_WINDOW_HANDLE;
		}

		//Set the title.
		XStoreName(_Context._Display, window, parameters._Title.Data());

		//Show the window.
		XMapWindow(_Context._Display, window);

		//Send a fullscreen request.
		if (parameters._FullScreen)
		{
			XEvent fullscreen_event{ };

			fullscreen_event.type = ClientMessage;
			fullscreen_event.xclient.window = window;
			fullscreen_event.xclient.message_type = _Context._NetWMStateAtom;
			fullscreen_event.xclient.format = 32;

			fullscreen_event.xclient.data.l[0] = 1;
			fullscreen_event.xclient.data.l[1] = _Context._NetWMStateFullscreenAtom;
			fullscreen_event.xclient.data.l[2] = 0;
			fullscreen_event.xclient.data.l[3] = 0;
			fullscreen_event.xclient.data.l[4] = 0;

			XSendEvent
			(
				_Context._Display,
				_Context._RootWindow,
				False,
				SubstructureRedirectMask | SubstructureNotifyMask,
				&fullscreen_event
			);
		}

		//Flush the display.
		XFlush(_Context._Display);

		//Register the delete window message.
		XSetWMProtocols(_Context._Display, window, &_Context._DeleteWindowAtom, 1);

		//Allocate the window data.
		WindowData *const RESTRICT window_data{ new WindowData() };

		//Set the parameters.
		window_data->_Parameters = parameters;

		//Set the window.
		window_data->_X11WindowData._Window = window;

		//set the OpenGL context.
		window_data->_X11WindowData._OpenGLContext = open_gl_context;

		//Set the final resolution.
		window_data->_FinalResolution = parameters._Resolution;

		//Set whether or now this window supports OpenGL.
		window_data->_SupportsOpenGL = supports_open_gl;

		//Add the window data.
		{
			SCOPED_LOCK(_WindowDataLock);
			_WindowData.Emplace(window_data);
		}

		//Return the window data!
		return window_data;
	}

	/*
	*	Returns a platform native window handle for the given window.
	*	Not all platforms may return a valid handle here, as the concept of a "window" may differ between platforms.
	*/
	NO_DISCARD Platform::PlatformNativeWindowHandle GetWindowHandle(const Platform::WindowHandle window) NOEXCEPT
	{
		Platform::PlatformNativeWindowHandle result;
		Memory::Copy(&result, &static_cast<WindowData *const RESTRICT>(window)->_X11WindowData._Window, sizeof(Window));
		return result;
	}

	/*
	*	Returns a platform native display handle for the given window.
	*	Not all platforms may return a valid handle here, as the concept of a "display" may differ between platforms.
	*/
	NO_DISCARD Platform::PlatformNativeWindowHandle GetDisplayHandle(const Platform::WindowHandle window) NOEXCEPT
	{
		return _Context._Display;
	}

	/*
	*	Returns a platform native surface handle for the given window.
	*	Not all platforms may return a valid handle here, as the concept of a "surface" may differ between platforms.
	*/
	NO_DISCARD Platform::PlatformNativeWindowHandle GetSurfaceHandle(const Platform::WindowHandle window) NOEXCEPT
	{
		//Linux does not understand the concept of a "surface" handle.
		return Platform::INVALID_WINDOW_HANDLE;
	}

	/*
	*	Prepares OpenGL for the given window.
	*/
	void PrepareOpenGL(const Platform::WindowHandle window) NOEXCEPT;

	/*
	*	Finalizes OpenGL for the given window.
	*/
	void FinalizeOpenGL(const Platform::WindowHandle window) NOEXCEPT;

    /*
	*	Destroys the given window.
	*/
	void Destroy(const Platform::WindowHandle window) NOEXCEPT
	{
		//Cache the window data.
		WindowData *const RESTRICT window_data{ static_cast<WindowData *const RESTRICT>(window) };

		//Remove it from the window data.
		_WindowData.Erase<false>(window_data);

		//Finally destroy the window data.
		delete window_data;
	}

private:

	/*
	*	Context class definition.
	*/
	class Context final
	{

	public:

		//Denotes whether or not this context is initialized.
		bool _Initialized{ false };

		//The display.
		Display *_Display{ nullptr };

		//The default screen.
		int32 _DefaulScreen{ INT32_MAXIMUM };

		//The root window.
		Window _RootWindow{ None };

		//The net WM state atom.
		Atom _NetWMStateAtom;

		//The net WM state fullscreen atom.
		Atom _NetWMStateFullscreenAtom;

		//The delete window atom.
		Atom _DeleteWindowAtom;

	};

    //The window data lock.
    SpinLock &_WindowDataLock;

    //The window data.
    DynamicArray<WindowData *RESTRICT> &_WindowData;

    //The context.
	Context _Context;

	/*
	*	Finds the window data with the given window.
	*/
	FORCE_INLINE NO_DISCARD WindowData *const RESTRICT FindWindowData(const Window window) noexcept
	{
		for (WindowData *const RESTRICT window_data : _WindowData)
		{
			if (window_data->_Parameters._Backend == Platform::WindowManager::Backend::X11 && window_data->_X11WindowData._Window == window)
			{
				return window_data;
			}
		}

		return nullptr;
	}

	/*
	*	Initializes the context.
	*/
	FORCE_INLINE NO_DISCARD bool InitializeContext() NOEXCEPT
	{
		//Return if the context is already initialized.
		if (_Context._Initialized)
		{
			return true;
		}

		//Try to open the display.
		_Context._Display = XOpenDisplay(nullptr);

		if (!_Context._Display)
		{
			return false;
		}

		//Retrieve the default screen.
		_Context._DefaulScreen = XDefaultScreen(_Context._Display);

		//Retrieve the root window.
		_Context._RootWindow = XRootWindow(_Context._Display, _Context._DefaulScreen);

		//Retrieve the delete window atom.
		_Context._DeleteWindowAtom = XInternAtom(_Context._Display, "WM_DELETE_WINDOW", False);

		//Retrieve the net WM state atom.
		_Context._NetWMStateAtom = XInternAtom(_Context._Display, "_NET_WM_STATE", False);

		//Retrieve the net WM state fullscreen atom.
		_Context._NetWMStateFullscreenAtom = XInternAtom(_Context._Display, "_NET_WM_STATE_FULLSCREEN", False);

		//The context is now initialized.
		_Context._Initialized = true;

		//Return success!
		return true;
	}

	/*
	*	Converts an X11 window to a handle.
	*/
	FORCE_INLINE NO_DISCARD Platform::PlatformNativeWindowHandle WindowToHandle(const Window window) NOEXCEPT
	{
		Platform::PlatformNativeWindowHandle result;
		Memory::Copy(&result, &window, sizeof(Window));
		return result;
	}

	/*
	*	Converts a handle to an X11 window.
	*/
	FORCE_INLINE NO_DISCARD Window HandleToWindow(const Platform::PlatformNativeWindowHandle window) NOEXCEPT
	{
		Window result;
		Memory::Copy(&result, &window, sizeof(Window));
		return result;
	}

	/*
	*	Tries to create an OpenGL window.
	*/
	NO_DISCARD Window TryCreateOpenGLWindow
	(
		const Platform::WindowManager::CreateParameters &parameters,
		const Window parent,
		XSetWindowAttributes window_attributes,
		Any<X11WindowData::X11_OPEN_GL_CONTEXT_SIZE> *const RESTRICT open_gl_context
	) NOEXCEPT;

};