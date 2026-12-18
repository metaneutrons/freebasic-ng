#include "fbgfx.bi"
#include "GL/gl.bi"
screencontrol fb.SET_GL_COLOR_RED_BITS, 1000
screenres 160, 120, 32, , fb.GFX_OPENGL
if err = 0 then end 7
screencontrol fb.SET_GL_COLOR_RED_BITS, 8
for iteration as integer = 1 to 5
    screenres 160, 120, 32, , fb.GFX_OPENGL
    if err <> 0 then end 1
    dim as string driver
    screeninfo , , , , , , driver
    if driver <> "OpenGL" then end 2
    dim as const zstring ptr version = glGetString(GL_VERSION)
    if version = 0 then end 3
    if ScreenGLProc("glClear") = 0 then end 8
    if instr(*version, "OpenGL ES") <> 0 then end 4
    for frame as integer = 1 to 3
        glMatrixMode GL_MODELVIEW
        glLoadIdentity
        glClearColor 0.25, 0.5, 0.75, 1
        glClear GL_COLOR_BUFFER_BIT
        dim as ubyte pixels(0 to 3)
        glReadPixels 80, 60, 1, 1, GL_RGBA, GL_UNSIGNED_BYTE, @pixels(0)
        if glGetError() <> GL_NO_ERROR then end 5
        if abs(cint(pixels(0))-64)>2 or abs(cint(pixels(1))-128)>2 or abs(cint(pixels(2))-191)>2 then end 6
        flip
    next
    screen 0
next
print "Wayland desktop EGL/OpenGL passed"
