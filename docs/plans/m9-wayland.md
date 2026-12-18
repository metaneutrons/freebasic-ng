# M9 — Native Wayland graphics

Epic [#240](https://github.com/metaneutrons/freebasic-ng/issues/240).
The starting implementation is [upstream #511](https://github.com/freebasic/fbc/pull/511);
the generated xdg-shell and xdg-decoration bindings retain their upstream
copyright and license notices.

## Integration (#241)

The Linux CMake option `FB_ENABLE_WAYLAND=ON` selects the backend. The default
remains off until the runtime and release qualifications in #242 and #243.
The option requires wayland-client, wayland-cursor and xkbcommon development
packages. EGL and wayland-egl are additionally required when OpenGL is enabled.
`FB_DISABLE_X11=ON` and `FB_DISABLE_OPENGL=ON` provide a software-only Wayland
configuration. Standard, multithreaded and PIC archives share the same sources
and dependencies. An installed library-dependency manifest describes the
actual build; older archives retain the historical X11 linking behavior.

Acceptance evidence includes staged compiler smoke tests of all archive
variants on Linux x86-64 and ARM64 in full, software-only and disabled
configurations. A headless Weston session must select Wayland, and an isolated
Xvfb session must retain X11 fallback.

## Runtime qualification (#242)

Qualify frame presentation, event delivery, pointer and keyboard mapping,
window lifecycle, fullscreen, EGL, and resource cleanup. Use compositor
fixtures in CI and document the limits of compositor-controlled windows.
Record the native runtime results in #242.

## Release qualification (#243)

After #241 and #242, qualify package dependencies, clean installations and
upgrades for Linux archives, Debian and AUR. Preserve X11-only builds and
non-Linux releases. Update the public platform and installation documentation
when the capability is qualified.
