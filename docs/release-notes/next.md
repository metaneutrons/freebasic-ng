# Release notes for the next version

Release Please generates the changelog from conventional commits. That record
is accurate but it does not say what a change means for someone who already has
the previous release installed. The release workflow copies the marked public
sections into the draft before it becomes visible. After a stable release,
reset this file to the template at the end.

<!-- freebasic-ng:public-release-notes:start -->

## Upgrading from FreeBASIC-NG 1.27.0

FreeBASIC-NG 1.28.1 is the first published release in the 1.28 series.
These upgrade notes apply when moving from 1.27.0 or earlier.

## `Operator Cast()` reference return types have distinct symbol names

C++ name mangling now distinguishes cast operators that return by value, by
reference, or by const reference. Mangled names for by-reference return types
include `R`, followed by `K` when the referenced type is const. Recompile both
the definitions and callers of affected operators, including those in static
and shared libraries, before linking them together. By-value symbol names are
unchanged.

## Native Wayland graphics on Linux

The Linux x86_64 and ARM64 archives, Debian packages and both AUR packages
include native Wayland alongside X11. The compiler links each graphics archive
using its installed dependency manifest. APT and AUR install the required
Wayland, XKB, EGL and Mesa dependencies; direct archive users should install
those libraries as described in the [Linux platform guide](https://github.com/metaneutrons/freebasic-ng/blob/main/docs/platform-support.md#linux-graphics).

The runtime supports shared-memory graphics, mapped keyboard and pointer
input, fixed logical screens, compositor-controlled fullscreen and explicit
EGL desktop OpenGL. The platform guide explains the limitations and X11
fallback. Upgrade the complete compiler installation and recompile existing
graphics programs to use Wayland.

<!-- freebasic-ng:public-release-notes:end -->

---

Template for the next cycle:

```markdown
# Release notes for the next version

Release Please generates the changelog from conventional commits. That record
is accurate but it does not say what a change means for someone who already has
the previous release installed. The release workflow copies the marked public
sections into the draft before it becomes visible. After a stable release,
reset this file to the template at the end.

<!-- freebasic-ng:public-release-notes:start -->

_No notes for the next release yet._

<!-- freebasic-ng:public-release-notes:end -->
```
