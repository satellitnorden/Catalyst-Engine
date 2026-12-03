#pragma once

//Core.
#include <Core/Essential/CatalystEssential.h>
#include <Core/General/Pair.h>

//Input.
#include <Input/InputCore.h>

//Wayland includes.
#include <Wayland/xdg-shell-client-protocol.h>
#include <Wayland/xdg-decoration-unstable-v1-client-protocol.h>
#include <wayland-client-protocol.h>
#include <linux/input-event-codes.h>
#if defined(CATALYST_HAS_OPEN_GL)
	#include <EGL/egl.h>
	#include <EGL/eglext.h>
	#include <wayland-egl.h>
#endif

//Mappings between Wayland key codes and keyboard buttons.
constexpr Pair<uint32_t, KeyboardButton> WAYLAND_KEY_CODE_TO_BUTTON[]
{
	{ KEY_BACKSPACE, KeyboardButton::Backspace },
	{ KEY_TAB, KeyboardButton::Tab },
	{ KEY_CLEAR, KeyboardButton::Clear },
	{ KEY_ENTER, KeyboardButton::Enter },
	{ KEY_PAUSE, KeyboardButton::Pause },
	{ KEY_CAPSLOCK, KeyboardButton::CapsLock },
	{ KEY_ESC, KeyboardButton::Escape },
	{ KEY_SPACE, KeyboardButton::Spacebar },
	{ KEY_PAGEUP, KeyboardButton::PageUp },
	{ KEY_PAGEDOWN, KeyboardButton::PageDown },
	{ KEY_HOME, KeyboardButton::Home },
	{ KEY_LEFT, KeyboardButton::LeftArrow },
	{ KEY_UP, KeyboardButton::UpArrow },
	{ KEY_RIGHT, KeyboardButton::RightArrow },
	{ KEY_DOWN, KeyboardButton::DownArrow },
	{ KEY_SELECT, KeyboardButton::Select },
	{ KEY_PRINT, KeyboardButton::Print },
	//{ KEY_EXECUTE, KeyboardButton::Execute },
	//{ KEY_PRINTSCREEN, KeyboardButton::PrintScreen },
	{ KEY_INSERT, KeyboardButton::Insert },
	{ KEY_DELETE, KeyboardButton::Delete },
	{ KEY_HELP, KeyboardButton::Help },

	{ KEY_0, KeyboardButton::ZERO },
	{ KEY_1, KeyboardButton::ONE },
	{ KEY_2, KeyboardButton::TWO },
	{ KEY_3, KeyboardButton::THREE },
	{ KEY_4, KeyboardButton::FOUR },
	{ KEY_5, KeyboardButton::FIVE },
	{ KEY_6, KeyboardButton::SIX },
	{ KEY_7, KeyboardButton::SEVEN },
	{ KEY_8, KeyboardButton::EIGHT },
	{ KEY_9, KeyboardButton::NINE },

    { KEY_A, KeyboardButton::A },
    { KEY_B, KeyboardButton::B },
    { KEY_C, KeyboardButton::C },
    { KEY_D, KeyboardButton::D },
    { KEY_E, KeyboardButton::E },
    { KEY_F, KeyboardButton::F },
    { KEY_G, KeyboardButton::G },
    { KEY_H, KeyboardButton::H },
    { KEY_I, KeyboardButton::I },
    { KEY_J, KeyboardButton::J },
    { KEY_K, KeyboardButton::K },
    { KEY_L, KeyboardButton::L },
    { KEY_M, KeyboardButton::M },
    { KEY_N, KeyboardButton::N },
    { KEY_O, KeyboardButton::O },
    { KEY_P, KeyboardButton::P },
    { KEY_Q, KeyboardButton::Q },
    { KEY_R, KeyboardButton::R },
    { KEY_S, KeyboardButton::S },
    { KEY_T, KeyboardButton::T },
    { KEY_U, KeyboardButton::U },
    { KEY_V, KeyboardButton::V },
    { KEY_W, KeyboardButton::W },
    { KEY_X, KeyboardButton::X },
    { KEY_Y, KeyboardButton::Y },
    { KEY_Z, KeyboardButton::Z },

    { KEY_LEFTMETA, KeyboardButton::LeftWindows },
    { KEY_RIGHTMETA, KeyboardButton::RightWindows },
    //{ KEY_APPLICATIONS, KeyboardButton::Applications },
    { KEY_SLEEP, KeyboardButton::Sleep },

    { KEY_KP0, KeyboardButton::NumpadZero },
    { KEY_KP1, KeyboardButton::NumpadOne },
    { KEY_KP2, KeyboardButton::NumpadTwo },
    { KEY_KP3, KeyboardButton::NumpadThree },
    { KEY_KP4, KeyboardButton::NumpadFour },
    { KEY_KP5, KeyboardButton::NumpadFive },
    { KEY_KP6, KeyboardButton::NumpadSix },
    { KEY_KP7, KeyboardButton::NumpadSeven },
    { KEY_KP8, KeyboardButton::NumpadEight },
    { KEY_KP9, KeyboardButton::NumpadNine },

    { KEY_KPASTERISK, KeyboardButton::MULTIPLY },
    { KEY_KPPLUS, KeyboardButton::ADD },
    //{ KEY_KPSEPARATOR, KeyboardButton::SEPARATOR },
    { KEY_KPMINUS, KeyboardButton::SUBTRACT },
    { KEY_KPCOMMA, KeyboardButton::DECIMAL },
    { KEY_KPSLASH, KeyboardButton::DIVIDE },

    { KEY_F1, KeyboardButton::F1 },
    { KEY_F2, KeyboardButton::F2 },
    { KEY_F3, KeyboardButton::F3 },
    { KEY_F4, KeyboardButton::F4 },
    { KEY_F5, KeyboardButton::F5 },
    { KEY_F6, KeyboardButton::F6 },
    { KEY_F7, KeyboardButton::F7 },
    { KEY_F8, KeyboardButton::F8 },
    { KEY_F9, KeyboardButton::F9 },
    { KEY_F10, KeyboardButton::F10 },
    { KEY_F11, KeyboardButton::F11 },
    { KEY_F12, KeyboardButton::F12 },
    { KEY_F13, KeyboardButton::F13 },
    { KEY_F14, KeyboardButton::F14 },
    { KEY_F15, KeyboardButton::F15 },
    { KEY_F16, KeyboardButton::F16 },
    { KEY_F17, KeyboardButton::F17 },
    { KEY_F18, KeyboardButton::F18 },
    { KEY_F19, KeyboardButton::F19 },
    { KEY_F20, KeyboardButton::F20 },
    { KEY_F21, KeyboardButton::F21 },
    { KEY_F22, KeyboardButton::F22 },
    { KEY_F23, KeyboardButton::F23 },
    { KEY_F24, KeyboardButton::F24 },

    { KEY_NUMLOCK, KeyboardButton::NumLock },
    { KEY_SCROLLLOCK, KeyboardButton::ScrollLock },
    { KEY_LEFTSHIFT, KeyboardButton::LeftShift },
    { KEY_RIGHTSHIFT, KeyboardButton::RightShift },
    { KEY_LEFTCTRL, KeyboardButton::LeftControl },
    { KEY_RIGHTCTRL, KeyboardButton::RightControl },
    { KEY_LEFTALT, KeyboardButton::LeftAlt },
    { KEY_RIGHTALT, KeyboardButton::RightAlt },

    //TODO: Add the rest - This should be enough for now. (:
};

/*
*	Returns the keyboard button for the given keycode.
*/
FORCE_INLINE NO_DISCARD KeyboardButton GetWaylandKeyboardButton(const uint32_t key_code) NOEXCEPT
{
	for (const Pair<uint32_t, KeyboardButton> &mapping : WAYLAND_KEY_CODE_TO_BUTTON)
	{
		if (mapping._First == key_code)
		{
			return mapping._Second;
		}
	}

	return KeyboardButton::NumberOfKeyboardButtons;
}