# M9 — Native Wayland graphics

Epic [#240](https://github.com/metaneutrons/freebasic-ng/issues/240).
The starting implementation is [upstream #511](https://github.com/freebasic/fbc/pull/511);
the generated xdg-shell and xdg-decoration bindings retain their upstream
copyright and license notices.

## Integration (#241)

The Linux CMake option `FB_ENABLE_WAYLAND=ON` selects the backend. The generic source-build default remains off. Linux release builds explicitly
enable the backend.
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

Run `bash test/wayland/qualify.sh <staged-fbc> full` on Linux x86-64 and ARM64
with `wayland-protocols`, `libwayland-dev`, `libxkbcommon-dev`, Weston and Mesa
installed. The software-only build runs the same command with `software`.
The local protocol fixture retains the attached shared-memory buffer until its
replacement, delays frame callbacks, and inspects actual pixel values. It
exercises partial redraws, 32-bit and 16-bit RGB, indexed colors and doubled
scanlines, keyboard state and shifted characters, pointer motion and deltas,
buttons, both scroll axes, focus changes, fullscreen configure/acknowledgment,
close and compositor disconnect. Five screen lifecycles must restore the
original file descriptor and thread counts. Headless Weston with Mesa software
rendering exercises repeated fullscreen sessions, desktop OpenGL compatibility
contexts, pixel readback and successive buffer swaps. `test/cmake/wayland-driver-smoke.sh` separately
exercises selection and X11 fallback.

The initial Wayland runtime has explicit limitations:

- A BASIC screen has a fixed logical size until the next `SCREEN` or
  `SCREENRES`. Windowed toplevels request matching minimum and maximum sizes.
  Fullscreen is compositor controlled, preserving the original framebuffer
  and using the compositor's centering and border fill for larger outputs.
  Alt+Enter requests a fullscreen transition; `GFX_NO_SWITCH` disables it.
- Wayland does not provide global window positioning or arbitrary pointer
  warping through the core protocol. Window position is reported unavailable
  (`-1, -1`), pointer position and clipping requests have no effect, and cursor
  visibility is supported within the surface. Scroll values count axis events.
- Keyboard input supports ASCII characters and mapped FreeBASIC scancodes and
  extended keys. Compose/IME, non-ASCII text and client-side key repeat remain
  unsupported. Output hotplug, multi-seat selection and fractional scaling are
  outside the initial backend's capabilities.
- EGL supports explicit desktop OpenGL rendering. Automatic/manual 2D mixing
  and requested GL scaling above one are left to the X11 backend when present.
  The initial backend does not guarantee monitor refresh synchronization,
  hardware acceleration or compositor-specific window decorations.

Release builds enable the option explicitly; existing source-build defaults remain unchanged.

## Release qualification (#243)

The Linux archive and Debian candidate jobs build with `FB_ENABLE_WAYLAND=ON`.
The native PR matrix packages and qualifies the extracted archive and archive
replacement from the preceding stable release. It installs the `.deb` in two
fresh Bookworm containers (clean install and predecessor upgrade) and verifies
all four graphics variants and the dependency manifest. AUR jobs generate the
actual source and binary PKGBUILDs from the same measured candidate archives,
build each package, qualify upgrades and clean installation, and verify
package dependencies. All installed candidates run the #242 compositor tests
and X11 fallback checks. The release workflow repeats these checks on the exact
tagged candidate before publication. Source-only X11 builds and non-Linux
release builds keep their configuration. See the [platform guide](../platform-support.md#linux-graphics).
