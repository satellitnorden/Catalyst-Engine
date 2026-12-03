#if defined(CATALYST_PLATFORM_LINUX)
//Header file.
#include <Platform/Platforms/Linux/Internal/X11/X11WindowManager.h>

//Third party.
#if defined(CATALYST_HAS_OPEN_GL)
    #include <GL/glx.h>
    #include <GL/glxext.h>
#endif

/*
*   X11 OpenGL context class definition.
*/
class X11OpenGLContext final
{

public:

    //The context.
#if defined(CATALYST_HAS_OPEN_GL)
    GLXContext _Context{ nullptr };

    //The visual info.
    XVisualInfo *RESTRICT _VisualInfo{ nullptr };

    //The colormap.
    Colormap _Colormap{ None };
#endif

};

/*
*	Prepares OpenGL for the given window.
*/
void X11WindowManager::PrepareOpenGL(const Platform::WindowHandle window) NOEXCEPT
{
#if defined(CATALYST_HAS_OPEN_GL)
	//Cache the window data.
	WindowData *const RESTRICT window_data{ static_cast<WindowData *const RESTRICT>(window) };

    //Set the current OpenGL context.
    glXMakeCurrent
    (
        _Context._Display,
        window_data->_X11WindowData._Window,
        window_data->_X11WindowData._OpenGLContext.Get<X11OpenGLContext>()->_Context
    );
#endif
}

/*
*	Finalizes OpenGL for the given window.
*/
void X11WindowManager::FinalizeOpenGL(const Platform::WindowHandle window) NOEXCEPT
{
#if defined(CATALYST_HAS_OPEN_GL)
	//Cache the window data.
	WindowData *const RESTRICT window_data{ static_cast<WindowData *const RESTRICT>(window) };

    //Swap the buffers.
    glXSwapBuffers
    (
        _Context._Display,
        window_data->_X11WindowData._Window
    );
#endif
}

/*
*	Destroys the given window.
*/
void X11WindowManager::Destroy(const Platform::WindowHandle window) NOEXCEPT
{
	//Cache the window data.
	WindowData *const RESTRICT window_data{ static_cast<WindowData *const RESTRICT>(window) };

#if defined(CATALYST_HAS_OPEN_GL)
    //Retrieve the OpenGL context.
    X11OpenGLContext *const RESTRICT open_gl_context{ window_data->_X11WindowData._OpenGLContext.Get<X11OpenGLContext>() };

    if (open_gl_context->_Context)
    {
        //Reset the current context.
        glXMakeCurrent(_Context._Display, None, nullptr);

        //Destroy the context.
        glXDestroyContext(_Context._Display, open_gl_context->_Context);
    }

    if (open_gl_context->_VisualInfo)
    {
        XFree(open_gl_context->_VisualInfo);
    }

    if (open_gl_context->_Colormap != None)
    {
        XFreeColormap(_Context._Display, open_gl_context->_Colormap);
    }
#endif

	//Destroy the window.
    if (window_data->_X11WindowData._Window != None)
    {
	    XDestroyWindow(_Context._Display, window_data->_X11WindowData._Window);
    }

	//Flush the dispaly.
	XFlush(_Context._Display);

	//Remove it from the window data.
	_WindowData.Erase<false>(window_data);

    //Finally destroy the window data.
	delete window_data;
}

/*
*	Tries to create an OpenGL window.
*/
NO_DISCARD Window X11WindowManager::TryCreateOpenGLWindow
(
	const Platform::WindowManager::CreateParameters &parameters,
	const Window parent,
    XSetWindowAttributes window_attributes,
	Any<X11WindowData::X11_OPEN_GL_CONTEXT_SIZE> *const RESTRICT open_gl_context
) NOEXCEPT
{
#if defined(CATALYST_HAS_OPEN_GL)
    //Choose the framebuffer config.
    constexpr int32 FRAMEBUFFER_ATTRIBUTES[]
    {
        GLX_X_RENDERABLE, True,
        GLX_DRAWABLE_TYPE, GLX_WINDOW_BIT,
        GLX_RENDER_TYPE, GLX_RGBA_BIT,

        GLX_RED_SIZE, 8,
        GLX_GREEN_SIZE, 8,
        GLX_BLUE_SIZE, 8,
        GLX_ALPHA_SIZE, 8,

        GLX_DEPTH_SIZE, 24,
        GLX_STENCIL_SIZE, 8,

        GLX_DOUBLEBUFFER, True,

        None
    };

    int32 number_of_framebuffer_configurations{ 0 };

    const GLXFBConfig *const RESTRICT framebuffer_configurations
    {
        glXChooseFBConfig
        (
            _Context._Display,
            _Context._DefaulScreen,
            FRAMEBUFFER_ATTRIBUTES,
            &number_of_framebuffer_configurations
        )
    };

    if (framebuffer_configurations == nullptr || number_of_framebuffer_configurations == 0)
    {
        return None;
    }

    //Retrieve the visual info.
    open_gl_context->Get<X11OpenGLContext>()->_VisualInfo = glXGetVisualFromFBConfig(_Context._Display, framebuffer_configurations[0]);

    if (!open_gl_context->Get<X11OpenGLContext>()->_VisualInfo)
    {
        return None;
    }

    //Create the colormap.
    open_gl_context->Get<X11OpenGLContext>()->_Colormap = XCreateColormap
    (
        _Context._Display,
        parent,
        open_gl_context->Get<X11OpenGLContext>()->_VisualInfo->visual,
        AllocNone
    );

    if (open_gl_context->Get<X11OpenGLContext>()->_Colormap == None)
    {
        return None;
    }

    //Configure the window attributes.
    window_attributes.colormap = open_gl_context->Get<X11OpenGLContext>()->_Colormap;

    //Create the window!
    const Window window
    {
        XCreateWindow
        (
            _Context._Display,
            parent,
            0,
            0,
            parameters._Resolution._Width,
            parameters._Resolution._Height,
            0,
            open_gl_context->Get<X11OpenGLContext>()->_VisualInfo->depth,
            InputOutput,
            open_gl_context->Get<X11OpenGLContext>()->_VisualInfo->visual,
            CWBorderPixel | CWColormap | CWEventMask,
            &window_attributes
        )
    };

    if (window == None)
    {
        return None;
    }

    //Retrieve the create context function.
    const PFNGLXCREATECONTEXTATTRIBSARBPROC glXCreateContextAttribsARB
    {
        reinterpret_cast<PFNGLXCREATECONTEXTATTRIBSARBPROC>
        (
            glXGetProcAddressARB
            (
                reinterpret_cast<const GLubyte *>("glXCreateContextAttribsARB")
            )
        )
    };
    
    if (!glXCreateContextAttribsARB)
    {
        return None;
    }

    //Create the context.
    constexpr int32 CONTEXT_ATTRIBUTES[]
    {
        GLX_CONTEXT_MAJOR_VERSION_ARB, 3,
        GLX_CONTEXT_MINOR_VERSION_ARB, 3,
        GLX_CONTEXT_PROFILE_MASK_ARB, GLX_CONTEXT_CORE_PROFILE_BIT_ARB,
        None
    };

    const GLXContext context
    {
        glXCreateContextAttribsARB
        (
            _Context._Display,
            framebuffer_configurations[0],
            nullptr,
            True,
            CONTEXT_ATTRIBUTES
        )
    };

    if (context == None)
    {
        return None;
    }

    //Set the current OpenGL context.
    glXMakeCurrent
    (
        _Context._Display,
        window,
        context
    );

    //Retrieve the function pointers for OpenGL.
    OpenGL::RetrieveOpenGLFunctionPointers();

    //Set the OpenGL context.
    open_gl_context->Get<X11OpenGLContext>()->_Context = context;

    //return the window.
    return window;
#else
    return None;
#endif
}
#endif