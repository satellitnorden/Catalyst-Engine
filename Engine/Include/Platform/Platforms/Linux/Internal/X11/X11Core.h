#pragma once

//Core.
#include <Core/Essential/CatalystEssential.h>
#include <Core/General/Pair.h>

//Input.
#include <Input/InputCore.h>

//Third party.
#include <X11/Xlib.h>
#include <X11/keysym.h>

//Mappings between X11 key codes and keyboard buttons.
constexpr Pair<KeySym, KeyboardButton> X11_KEY_CODE_MAPPINGS[]
{
    { XK_BackSpace, KeyboardButton::Backspace },
    { XK_Tab, KeyboardButton::Tab },
    { XK_Clear, KeyboardButton::Clear },
    { XK_Return, KeyboardButton::Enter },
    { XK_Pause, KeyboardButton::Pause },
    { XK_Caps_Lock, KeyboardButton::CapsLock },
    { XK_Escape, KeyboardButton::Escape },
    { XK_space, KeyboardButton::Spacebar },
    { XK_Page_Up, KeyboardButton::PageUp },
    { XK_Page_Down, KeyboardButton::PageDown },
    { XK_Home, KeyboardButton::Home },
    { XK_Left, KeyboardButton::LeftArrow },
    { XK_Up, KeyboardButton::UpArrow },
    { XK_Right, KeyboardButton::RightArrow },
    { XK_Down, KeyboardButton::DownArrow },
    { XK_Select, KeyboardButton::Select },
    { XK_Print, KeyboardButton::Print },
    { XK_Execute, KeyboardButton::Execute },
    //{ XK_3270_PrintScreen, KeyboardButton::PrintScreen },
    { XK_Insert, KeyboardButton::Insert },
    { XK_Delete, KeyboardButton::Delete },
    { XK_Help, KeyboardButton::Help },

    { XK_0, KeyboardButton::ZERO },
    { XK_1, KeyboardButton::ONE },
    { XK_2, KeyboardButton::TWO },
    { XK_3, KeyboardButton::THREE },
    { XK_4, KeyboardButton::FOUR },
    { XK_5, KeyboardButton::FIVE },
    { XK_6, KeyboardButton::SIX },
    { XK_7, KeyboardButton::SEVEN },
    { XK_8, KeyboardButton::EIGHT },
    { XK_9, KeyboardButton::NINE },

    { XK_a, KeyboardButton::A },
    { XK_b, KeyboardButton::B },
    { XK_c, KeyboardButton::C },
    { XK_d, KeyboardButton::D },
    { XK_e, KeyboardButton::E },
    { XK_f, KeyboardButton::F },
    { XK_g, KeyboardButton::G },
    { XK_h, KeyboardButton::H },
    { XK_i, KeyboardButton::I },
    { XK_j, KeyboardButton::J },
    { XK_k, KeyboardButton::K },
    { XK_l, KeyboardButton::L },
    { XK_m, KeyboardButton::M },
    { XK_n, KeyboardButton::N },
    { XK_o, KeyboardButton::O },
    { XK_p, KeyboardButton::P },
    { XK_q, KeyboardButton::Q },
    { XK_r, KeyboardButton::R },
    { XK_s, KeyboardButton::S },
    { XK_t, KeyboardButton::T },
    { XK_u, KeyboardButton::U },
    { XK_v, KeyboardButton::V },
    { XK_w, KeyboardButton::W },
    { XK_x, KeyboardButton::X },
    { XK_y, KeyboardButton::Y },
    { XK_z, KeyboardButton::Z },

    { XK_Meta_L, KeyboardButton::LeftWindows },
    { XK_Meta_R, KeyboardButton::RightWindows },
    //{ XK_Meta_R, KeyboardButton::Applications },
    //{ XK_Meta_R, KeyboardButton::Sleep },

    { XK_multiply, KeyboardButton::MULTIPLY },
    { XK_KP_Add, KeyboardButton::ADD },
    { XK_KP_Separator, KeyboardButton::SEPARATOR },
    { XK_KP_Subtract, KeyboardButton::SUBTRACT },
    { XK_KP_Decimal, KeyboardButton::DECIMAL },
    { XK_KP_Divide, KeyboardButton::DIVIDE },

    { XK_F1, KeyboardButton::F1 },
    { XK_F2, KeyboardButton::F2 },
    { XK_F3, KeyboardButton::F3 },
    { XK_F4, KeyboardButton::F4 },
    { XK_F5, KeyboardButton::F5 },
    { XK_F6, KeyboardButton::F6 },
    { XK_F7, KeyboardButton::F7 },
    { XK_F8, KeyboardButton::F8 },
    { XK_F9, KeyboardButton::F9 },
    { XK_F10, KeyboardButton::F10 },
    { XK_F11, KeyboardButton::F11 },
    { XK_F12, KeyboardButton::F12 },

    { XK_Num_Lock, KeyboardButton::NumLock },
    { XK_Scroll_Lock, KeyboardButton::ScrollLock },
    { XK_Shift_L, KeyboardButton::LeftShift },
    { XK_Shift_R, KeyboardButton::RightShift },
    { XK_Control_L, KeyboardButton::LeftControl },
    { XK_Control_R, KeyboardButton::RightControl },
    { XK_Alt_L, KeyboardButton::LeftAlt },
    { XK_Alt_R, KeyboardButton::RightAlt },

    //TODO: Add the rest - This should be enough for now. (:
};