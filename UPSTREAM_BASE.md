# Upstream base and synchronization

FreeBASIC-NG is a fork of the [FreeBASIC compiler](https://github.com/freebasic/fbc).
It aims for source compatibility with the upstream development line and has its
own versioning, platform support, build system and releases.

## Historical base

- Upstream branch: `master`
- Common ancestor: [`5714d10adb21ba0d5d65d7d497ac32f509bb95ff`](https://github.com/freebasic/fbc/commit/5714d10adb21ba0d5d65d7d497ac32f509bb95ff)
- Base commit date: 2026-04-05
- Upstream development version: `1.20.0`

## Synchronization status

Upstream `master` was reviewed through
[`03b4c6d6ee37be65d153d41e52b5888cbedbe0d3`](https://github.com/freebasic/fbc/commit/03b4c6d6ee37be65d153d41e52b5888cbedbe0d3)
(2026-12-17), as of 2026-12-18. FreeBASIC-NG's current release is `1.27.0`.
Changes are selectively backported and adapted to NG's supported targets and
CMake build. The common ancestor records Git ancestry, while the table records
integration of individual patches, including selected open upstream PRs.

| Upstream PR | FreeBASIC-NG PR | Integration |
| --- | --- | --- |
| [#470](https://github.com/freebasic/fbc/pull/470) | [#163](https://github.com/metaneutrons/freebasic-ng/pull/163) | Tool output parsing adapted |
| [#479](https://github.com/freebasic/fbc/pull/479) | [#160](https://github.com/metaneutrons/freebasic-ng/pull/160) | Selected Darwin and Clang repairs |
| [#484](https://github.com/freebasic/fbc/pull/484), [#486](https://github.com/freebasic/fbc/pull/486), [#487](https://github.com/freebasic/fbc/pull/487), [#488](https://github.com/freebasic/fbc/pull/488), [#489](https://github.com/freebasic/fbc/pull/489), [#490](https://github.com/freebasic/fbc/pull/490), [#491](https://github.com/freebasic/fbc/pull/491), [#492](https://github.com/freebasic/fbc/pull/492) | [#210](https://github.com/metaneutrons/freebasic-ng/pull/210) | Reviewed graphics, Windows and compiler fixes integrated |
| [#494](https://github.com/freebasic/fbc/pull/494) | [#217](https://github.com/metaneutrons/freebasic-ng/pull/217) | BSD sed warning normalization integrated |
| [#496](https://github.com/freebasic/fbc/pull/496) | [#212](https://github.com/metaneutrons/freebasic-ng/pull/212) | Syntax-only mode adapted and hardened |
| [#501](https://github.com/freebasic/fbc/pull/501) | [#247](https://github.com/metaneutrons/freebasic-ng/pull/247) | Android compiler runtime archive ordering and arithmetic regression backported |
| [#502](https://github.com/freebasic/fbc/pull/502), [#503](https://github.com/freebasic/fbc/pull/503) | [#210](https://github.com/metaneutrons/freebasic-ng/pull/210), [#236](https://github.com/metaneutrons/freebasic-ng/pull/236) | Fixes and follow-up regressions integrated |
| [#504](https://github.com/freebasic/fbc/pull/504) | [#210](https://github.com/metaneutrons/freebasic-ng/pull/210) | GAS64 `movd` peephole fix and regression integrated (also reviewed as #500) |
| [#505](https://github.com/freebasic/fbc/pull/505) | [#216](https://github.com/metaneutrons/freebasic-ng/pull/216) | Temporary WSTRING cleanup integrated |
| [#507](https://github.com/freebasic/fbc/pull/507) | [#232](https://github.com/metaneutrons/freebasic-ng/pull/232), [#237](https://github.com/metaneutrons/freebasic-ng/pull/237) | Darwin thread stack and cycle profiler adapted |
| [#508](https://github.com/freebasic/fbc/pull/508) | [#235](https://github.com/metaneutrons/freebasic-ng/pull/235) | Framework linking adapted to existing Clang driver |
| [#509](https://github.com/freebasic/fbc/pull/509) | [#231](https://github.com/metaneutrons/freebasic-ng/pull/231) | Darwin C++ interoperability tests adapted |
| [#510](https://github.com/freebasic/fbc/pull/510) | [#238](https://github.com/metaneutrons/freebasic-ng/pull/238) | Intel Darwin Mach-O GAS64 support adapted |
| [#511](https://github.com/freebasic/fbc/pull/511) | [#244](https://github.com/metaneutrons/freebasic-ng/pull/244) | Optional native Wayland backend integrated; runtime qualification tracked in [#242](https://github.com/metaneutrons/freebasic-ng/issues/242) |
| [#512](https://github.com/freebasic/fbc/pull/512) | [#218](https://github.com/metaneutrons/freebasic-ng/pull/218) | GAS64 ABI and register fixes backported |
| [#537](https://github.com/freebasic/fbc/pull/537), [#539](https://github.com/freebasic/fbc/pull/539) | [#224](https://github.com/metaneutrons/freebasic-ng/pull/224) | ELF GNU-stack annotations backported |
| [#538](https://github.com/freebasic/fbc/pull/538) | [#229](https://github.com/metaneutrons/freebasic-ng/pull/229) | GAS64 variadic and floating-point fixes backported |
| [#540](https://github.com/freebasic/fbc/pull/540) | [#226](https://github.com/metaneutrons/freebasic-ng/pull/226), [#230](https://github.com/metaneutrons/freebasic-ng/pull/230) | GAS64 memory operations and small aggregate returns backported |
| [#541](https://github.com/freebasic/fbc/pull/541) | [#225](https://github.com/metaneutrons/freebasic-ng/pull/225), [#226](https://github.com/metaneutrons/freebasic-ng/pull/226), [#227](https://github.com/metaneutrons/freebasic-ng/pull/227), [#228](https://github.com/metaneutrons/freebasic-ng/pull/228) | Compiler fixes and regressions backported in four PRs |
| [#547](https://github.com/freebasic/fbc/pull/547) | [#234](https://github.com/metaneutrons/freebasic-ng/pull/234) | Descriptor subtype replacement backported |
| [#549](https://github.com/freebasic/fbc/pull/549) | [`c58d048`](https://github.com/freebasic/fbc/commit/c58d04879114f4e83c02b2b65ba45cabecefad45) (upstream patch) | Cast-operator reference return mangling and regression backported |

## Maintenance

Update this record in each upstream integration PR. Link the original upstream
PR and the corresponding NG PR, describing the scope of any adaptations or
remaining work. Advance the reviewed upstream snapshot after checking new
upstream changes. Update the common ancestor only when Git ancestry actually
changes through a merge or rebase.

FreeBASIC-NG is a separate distribution and is not an official FreeBASIC
release or affiliated with the upstream maintainers.
