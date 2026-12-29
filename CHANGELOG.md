# Changelog

## [1.28.1](https://github.com/metaneutrons/freebasic-ng/compare/v1.28.0...v1.28.1) (2026-12-29)


### Bug Fixes

* **ci:** support macOS Bash in release builds ([#255](https://github.com/metaneutrons/freebasic-ng/issues/255)) ([1193833](https://github.com/metaneutrons/freebasic-ng/commit/119383313f96644efaef1e31f01b6b39a0eba47f))

## [1.28.0](https://github.com/metaneutrons/freebasic-ng/compare/v1.27.0...v1.28.0) (2026-12-29)


### Features

* **gfxlib:** integrate optional native Linux Wayland backend ([#244](https://github.com/metaneutrons/freebasic-ng/issues/244)) ([f9778dd](https://github.com/metaneutrons/freebasic-ng/commit/f9778dded93cdeda041856b448ddc69280ea7759))
* **release:** qualify and enable native Wayland Linux packages ([#249](https://github.com/metaneutrons/freebasic-ng/issues/249)) ([422f72e](https://github.com/metaneutrons/freebasic-ng/commit/422f72e1dab0bc9337102d474615b9c252d19df5))


### Bug Fixes

* **compiler:** link Android compiler runtime after program objects ([#247](https://github.com/metaneutrons/freebasic-ng/issues/247)) ([049bfc6](https://github.com/metaneutrons/freebasic-ng/commit/049bfc6597e7815cf370a6c4a7554412ab5f3d40))
* **compiler:** mangle cast operators returning by reference ([#253](https://github.com/metaneutrons/freebasic-ng/issues/253)) ([f11089e](https://github.com/metaneutrons/freebasic-ng/commit/f11089e3ce3b7ae4295b00f5dfc3de774f88131d))
* **gfxlib:** qualify native Wayland rendering and input lifecycle ([#248](https://github.com/metaneutrons/freebasic-ng/issues/248)) ([8c01b0b](https://github.com/metaneutrons/freebasic-ng/commit/8c01b0b7e80205086a529c0489e340d2b354e8df))

## [1.27.0](https://github.com/metaneutrons/freebasic-ng/compare/v1.26.1...v1.27.0) (2026-12-18)


### Features

* **darwin:** support framework names in inclib directives ([#235](https://github.com/metaneutrons/freebasic-ng/issues/235)) ([a21851c](https://github.com/metaneutrons/freebasic-ng/commit/a21851c27753a54f9bcc327b4b036adf696180d7))
* **gas64:** support Mach-O code generation on Intel macOS ([#238](https://github.com/metaneutrons/freebasic-ng/issues/238)) ([0b1b9b6](https://github.com/metaneutrons/freebasic-ng/commit/0b1b9b60f8086759155131e8c8eb9852f2180372))


### Bug Fixes

* **compiler:** replace descriptor subtypes when cloning AST scopes ([#234](https://github.com/metaneutrons/freebasic-ng/issues/234)) ([5e68360](https://github.com/metaneutrons/freebasic-ng/commit/5e683600b0d8637191ce862ea52a2db389e228e2))
* **rtlib:** give Darwin threads an 8 MiB default stack ([#232](https://github.com/metaneutrons/freebasic-ng/issues/232)) ([28d6bd3](https://github.com/metaneutrons/freebasic-ng/commit/28d6bd3592910e8215fc906d2e97104cbebc6181))
* **rtlib:** restore the Darwin cycle profiler with Mach-O sections ([#237](https://github.com/metaneutrons/freebasic-ng/issues/237)) ([79a2129](https://github.com/metaneutrons/freebasic-ng/commit/79a2129262b29c60864123365721b9e02fd740e7))
* **tests:** link Darwin C++ interoperability tests with libc++ ([#231](https://github.com/metaneutrons/freebasic-ng/issues/231)) ([6e05832](https://github.com/metaneutrons/freebasic-ng/commit/6e05832040fece6053a89cb0936301e6b93c3064))

## [1.26.1](https://github.com/metaneutrons/freebasic-ng/compare/v1.26.0...v1.26.1) (2026-12-17)


### Bug Fixes

* **compiler:** correct Unicode escape lengths, macro comments and QB masks ([#225](https://github.com/metaneutrons/freebasic-ng/issues/225)) ([f005be4](https://github.com/metaneutrons/freebasic-ng/commit/f005be496160d279ebc661a3fa5ee2e728997d97))
* **compiler:** disambiguate BASIC symbols that match assembler keywords ([#228](https://github.com/metaneutrons/freebasic-ng/issues/228)) ([d247763](https://github.com/metaneutrons/freebasic-ng/commit/d24776379056be92a40eb0a753c8296f5a97598e))
* **compiler:** mark x86 ELF stacks non-executable ([#224](https://github.com/metaneutrons/freebasic-ng/issues/224)) ([2ec578a](https://github.com/metaneutrons/freebasic-ng/commit/2ec578af59920484818912d3931d229b08d309f7))
* **compiler:** preserve AS ANY prototypes and accept BYREF arrays ([#227](https://github.com/metaneutrons/freebasic-ng/issues/227)) ([ae37e77](https://github.com/metaneutrons/freebasic-ng/commit/ae37e7756f3a82db6a4d5856a05183f5b88ab202))
* **compiler:** use _setjmpex for Windows ARM64 non-SEH jumps ([#223](https://github.com/metaneutrons/freebasic-ng/issues/223)) ([d5cb272](https://github.com/metaneutrons/freebasic-ng/commit/d5cb27274c637dd43cec0cbbe6dfcefa5dd456fa))
* **gas64:** backport memory operations and small aggregate returns ([#230](https://github.com/metaneutrons/freebasic-ng/issues/230)) ([7cc9e89](https://github.com/metaneutrons/freebasic-ng/commit/7cc9e89c07586219f748818a81929060d9366e0d))
* **gas64:** backport variadic calls and floating-point argument fixes ([#229](https://github.com/metaneutrons/freebasic-ng/issues/229)) ([dd0d94f](https://github.com/metaneutrons/freebasic-ng/commit/dd0d94f9608cb08be0fccae3f622b3bb20e5c5f1))
* **gas64:** initialize nested fixed strings with safe eight-byte fills ([#226](https://github.com/metaneutrons/freebasic-ng/issues/226)) ([e0758c9](https://github.com/metaneutrons/freebasic-ng/commit/e0758c921a1496eb4a839c23cdd20cebe1fc2f2c))
* **release:** wait for Homebrew formula qualification ([#219](https://github.com/metaneutrons/freebasic-ng/issues/219)) ([1bc4d1a](https://github.com/metaneutrons/freebasic-ng/commit/1bc4d1a69f665f189c16352327ca17e271f38cf2))

## [1.26.0](https://github.com/metaneutrons/freebasic-ng/compare/v1.25.2...v1.26.0) (2026-11-26)


### Features

* add -fsyntax, a parse-and-type-check mode ([#212](https://github.com/metaneutrons/freebasic-ng/issues/212)) ([89533cc](https://github.com/metaneutrons/freebasic-ng/commit/89533ccce26927842cca3b71a113d85181f2d7f3))
* **release:** publish the MorphOS PowerPC target SDK ([#215](https://github.com/metaneutrons/freebasic-ng/issues/215)) ([cfb1de4](https://github.com/metaneutrons/freebasic-ng/commit/cfb1de4d3c1903ab0e4280c37ada93bf40261124))


### Bug Fixes

* **ci:** scope documentation pushes ([5e00c9c](https://github.com/metaneutrons/freebasic-ng/commit/5e00c9cb50c727a3f0f5a01d72cf168b63b39d59))
* **ci:** scope documentation-only pull requests ([eade2f5](https://github.com/metaneutrons/freebasic-ng/commit/eade2f586316769df0e85ee6e657e44c27b1a1e6))
* **compiler:** fold WChr literals for target WChar width ([#208](https://github.com/metaneutrons/freebasic-ng/issues/208)) ([2f9bde5](https://github.com/metaneutrons/freebasic-ng/commit/2f9bde5abf0da881ea1c033b467862875a422934)), closes [#207](https://github.com/metaneutrons/freebasic-ng/issues/207)
* **compiler:** release temporary WSTRING results ([#216](https://github.com/metaneutrons/freebasic-ng/issues/216)) ([de9dc07](https://github.com/metaneutrons/freebasic-ng/commit/de9dc07fb0ec42810d609aabeb1b348ad5765980))
* **gas64:** backport x86-64 ABI and register fixes ([#218](https://github.com/metaneutrons/freebasic-ng/issues/218)) ([bb4773b](https://github.com/metaneutrons/freebasic-ng/commit/bb4773b8dc2e07975d2222c9646e5441253bda8c))
* integrate reviewed upstream patches 484-503 ([#210](https://github.com/metaneutrons/freebasic-ng/issues/210)) ([03ad0fe](https://github.com/metaneutrons/freebasic-ng/commit/03ad0fe028fc4cef6768d8a18be4f41a999e2dd9))
* **readme:** make badges render reliably ([d04b681](https://github.com/metaneutrons/freebasic-ng/commit/d04b681d328f9b63ab3030be71eedab53a4e23ff))
* **tests:** normalize warning output with BSD sed ([#217](https://github.com/metaneutrons/freebasic-ng/issues/217)) ([d5bb3ec](https://github.com/metaneutrons/freebasic-ng/commit/d5bb3ec2e693b214f358c9ae28f9a64cc5b4f7a7))

## [1.25.2](https://github.com/metaneutrons/freebasic-ng/compare/v1.25.1...v1.25.2) (2026-10-29)


### Bug Fixes

* **readme:** present complete release matrix ([95dee39](https://github.com/metaneutrons/freebasic-ng/commit/95dee39f035ee9d5467bae91734f5b035a9b2a7e))

## [1.25.1](https://github.com/metaneutrons/freebasic-ng/compare/v1.25.0...v1.25.1) (2026-10-29)


### Bug Fixes

* **release:** trust qualification Homebrew tap ([4839a76](https://github.com/metaneutrons/freebasic-ng/commit/4839a7695dd9a0eb8174bd524e77a81531078e7e))

## [1.25.0](https://github.com/metaneutrons/freebasic-ng/compare/v1.24.4...v1.25.0) (2026-10-29)


### Features

* **darwin:** add native Cocoa graphics baseline ([#175](https://github.com/metaneutrons/freebasic-ng/issues/175)) ([a944e5a](https://github.com/metaneutrons/freebasic-ng/commit/a944e5af71fba4529ac9f7c889ac5b615c885743))
* **darwin:** complete native Cocoa input and window controls ([#176](https://github.com/metaneutrons/freebasic-ng/issues/176)) ([13512e4](https://github.com/metaneutrons/freebasic-ng/commit/13512e4155941d6fad077a849ed2e1135585da6d))


### Bug Fixes

* **build:** stop building the PIC runtime for Darwin ([#162](https://github.com/metaneutrons/freebasic-ng/issues/162)) ([b8fa2dd](https://github.com/metaneutrons/freebasic-ng/commit/b8fa2dd7b5abdc8267434feef2e1ba7e63f9934f))
* **compiler:** branch directly to ON ERROR handlers ([#191](https://github.com/metaneutrons/freebasic-ng/issues/191)) ([0c36e1a](https://github.com/metaneutrons/freebasic-ng/commit/0c36e1a64c84165a8a32124e1cc23d778e6cf4c6))
* **compiler:** read tool output with LINE INPUT ([#163](https://github.com/metaneutrons/freebasic-ng/issues/163)) ([6287bf8](https://github.com/metaneutrons/freebasic-ng/commit/6287bf83c60507ece5b8cc41d3a001c830913ade))
* **darwin:** align packaged binaries with macOS 11 target ([#179](https://github.com/metaneutrons/freebasic-ng/issues/179)) ([8356d3c](https://github.com/metaneutrons/freebasic-ng/commit/8356d3c6f613daced366e403679befbd380dafda))
* **darwin:** compile exx checks with AppleClang 21 ([#196](https://github.com/metaneutrons/freebasic-ng/issues/196)) ([98eeddd](https://github.com/metaneutrons/freebasic-ng/commit/98eeddd636e97b24a72a0be2caef61f8cc3fd224))
* **darwin:** compile user objects for macOS 11 ([#180](https://github.com/metaneutrons/freebasic-ng/issues/180)) ([44b5f1b](https://github.com/metaneutrons/freebasic-ng/commit/44b5f1b7002fe252871286f342e98e4f825f8e0b))
* **release:** generate Homebrew-auditable formula ([#181](https://github.com/metaneutrons/freebasic-ng/issues/181)) ([a60609d](https://github.com/metaneutrons/freebasic-ng/commit/a60609d219e70ba1c145109b157960d85b87f019))
* **release:** include public notes before publishing candidate ([#178](https://github.com/metaneutrons/freebasic-ng/issues/178)) ([ac80123](https://github.com/metaneutrons/freebasic-ng/commit/ac80123b463de38d84d701c0f20992c20a7c5f56))
* **release:** trust disposable Homebrew audit tap ([14a6dd3](https://github.com/metaneutrons/freebasic-ng/commit/14a6dd39e3e410c059a92961e3c29d9219b36f20))
* repair the Darwin toolchain and the clang error path ([#160](https://github.com/metaneutrons/freebasic-ng/issues/160)) ([b80eb9e](https://github.com/metaneutrons/freebasic-ng/commit/b80eb9edc159484b70ee487942e58ab411916d90))
* **runtime:** restore frames for nonlocal error handlers ([#165](https://github.com/metaneutrons/freebasic-ng/issues/165)) ([3094c9c](https://github.com/metaneutrons/freebasic-ng/commit/3094c9c18903403c794ba17af8f390e51dd0cb76))

## [1.24.4](https://github.com/metaneutrons/freebasic-ng/compare/v1.24.3...v1.24.4) (2026-09-13)


### Bug Fixes

* **release:** clean Homebrew qualification install ([#154](https://github.com/metaneutrons/freebasic-ng/issues/154)) ([e8a1ab9](https://github.com/metaneutrons/freebasic-ng/commit/e8a1ab9e01141b419e872844b968d2bbf82b6928))

## [1.24.3](https://github.com/metaneutrons/freebasic-ng/compare/v1.24.2...v1.24.3) (2026-09-13)


### Bug Fixes

* **release:** allow first Homebrew qualification ([#152](https://github.com/metaneutrons/freebasic-ng/issues/152)) ([26a7e6f](https://github.com/metaneutrons/freebasic-ng/commit/26a7e6f474a017e26e62f39fc3c7bad849a5ec66))

## [1.24.2](https://github.com/metaneutrons/freebasic-ng/compare/v1.24.1...v1.24.2) (2026-09-13)


### Bug Fixes

* **release:** fetch prior Homebrew formula directly ([#150](https://github.com/metaneutrons/freebasic-ng/issues/150)) ([4ed217d](https://github.com/metaneutrons/freebasic-ng/commit/4ed217d76b3d90c8dd80da5475881d52617ae1c1))

## [1.24.1](https://github.com/metaneutrons/freebasic-ng/compare/v1.24.0...v1.24.1) (2026-09-13)


### Bug Fixes

* **release:** force-remove preinstalled Homebrew taps ([#148](https://github.com/metaneutrons/freebasic-ng/issues/148)) ([14d9dc9](https://github.com/metaneutrons/freebasic-ng/commit/14d9dc9746645405939aee23ae4f24242f4b0f7f))

## [1.24.0](https://github.com/metaneutrons/freebasic-ng/compare/v1.23.2...v1.24.0) (2026-09-13)


### Features

* 68000 support - FreeBASIC runs on A500/A600/A1000! ([bd1ee0a](https://github.com/metaneutrons/freebasic-ng/commit/bd1ee0a9da045b1854b408c08e631117183fddce))
* add Amiga/AROS/MorphOS/AmigaOS4 target definitions ([a48a0cb](https://github.com/metaneutrons/freebasic-ng/commit/a48a0cb60789a09f35debd638fcc40a8e8431c58))
* add default libraries for Amiga targets ([e917dc4](https://github.com/metaneutrons/freebasic-ng/commit/e917dc48a632f8fbb0fb66117f52c8d633782017))
* add shell completion scripts ([5714d10](https://github.com/metaneutrons/freebasic-ng/commit/5714d10adb21ba0d5d65d7d497ac32f509bb95ff))
* add shell completion scripts ([7f08314](https://github.com/metaneutrons/freebasic-ng/commit/7f083147fa57db4feafc6c2ea9fdd9662997ea05))
* all AmigaOS libraries - 923 functions in 48 .bi files ([5ebd461](https://github.com/metaneutrons/freebasic-ng/commit/5ebd4612d39fb06ded9f9f5499bc6ebf46fc676e))
* **amiga:** add m68k runtime smoke coverage ([#100](https://github.com/metaneutrons/freebasic-ng/issues/100)) ([a6fa98c](https://github.com/metaneutrons/freebasic-ng/commit/a6fa98c77bf7dd6033c9278a115140fc6ed0d807)), closes [#67](https://github.com/metaneutrons/freebasic-ng/issues/67) [#68](https://github.com/metaneutrons/freebasic-ng/issues/68)
* AmigaOS graphics - Screen/Pset/Line via intuition+graphics.library ([6590b0a](https://github.com/metaneutrons/freebasic-ng/commit/6590b0a3cb5b6a40a46347b38ac2366398c51827))
* AmigaOS m68k rtlib port - Hello World works ([5be6cf2](https://github.com/metaneutrons/freebasic-ng/commit/5be6cf23bd2e595c3c2ecd74dd2f5d7dfd4902b1))
* complete Amiga build pipeline with vamos testing ([17b54d3](https://github.com/metaneutrons/freebasic-ng/commit/17b54d3f71d19d2bc1254d00b4815692a0d13d29))
* complete Amiga target support in compiler ([3b75ada](https://github.com/metaneutrons/freebasic-ng/commit/3b75ada542f8ffa6b7133ba9ed152c6ce5550770))
* File I/O and Input for AmigaOS ([f8026c5](https://github.com/metaneutrons/freebasic-ng/commit/f8026c522a7e62639a0f539b9bf73c4691253e33))
* Float support and improved Input for AmigaOS ([493063e](https://github.com/metaneutrons/freebasic-ng/commit/493063e6aa8f33358383492e0efc3293a7be1587))
* FreeBASIC headers for AmigaOS APIs (.bi files) ([bf4c6aa](https://github.com/metaneutrons/freebasic-ng/commit/bf4c6aab6280050d1d0f4be752b4f962d2209be6))
* FreeBASIC Print works on AmigaOS m68k! ([45d0917](https://github.com/metaneutrons/freebasic-ng/commit/45d09179d8eea605ad55bf24889ad04332aa0e6c))
* full FreeBASIC runtime for AmigaOS - loops, strings, math work! ([50aa5a0](https://github.com/metaneutrons/freebasic-ng/commit/50aa5a0d1216105a1696f681430f28b46a96d106))
* full libfb.a works on AmigaOS + Sleep/Timer ([9bb6929](https://github.com/metaneutrons/freebasic-ng/commit/9bb6929c60eaebca8e7beb79f4f144fff0efc255))
* **packaging:** generate distribution channel metadata ([#88](https://github.com/metaneutrons/freebasic-ng/issues/88)) ([528545d](https://github.com/metaneutrons/freebasic-ng/commit/528545d7876e12136028f50cc914359a297603cd))
* replace generated bootstrap C with verified seeds ([#140](https://github.com/metaneutrons/freebasic-ng/issues/140)) ([8cc25c3](https://github.com/metaneutrons/freebasic-ng/commit/8cc25c3662e75579a7e331edc7519e265f0933ea))
* soft-float support for 68020 without FPU ([1b130fc](https://github.com/metaneutrons/freebasic-ng/commit/1b130fcda229ca21db45a0a4637c2880ddc59d7c))
* verify Tier 1 CMake host builds ([#74](https://github.com/metaneutrons/freebasic-ng/issues/74)) ([d9d75e3](https://github.com/metaneutrons/freebasic-ng/commit/d9d75e393f95c4c046cf6c5ce18ba3df45abe2e5)), closes [#60](https://github.com/metaneutrons/freebasic-ng/issues/60) [#61](https://github.com/metaneutrons/freebasic-ng/issues/61)


### Bug Fixes

* address all upstream PR [#472](https://github.com/metaneutrons/freebasic-ng/issues/472) review findings ([0b28031](https://github.com/metaneutrons/freebasic-ng/commit/0b2803195eda9fabdd50ca9206711d87023c6836))
* address upstream review findings for Amiga port ([0e1fd2f](https://github.com/metaneutrons/freebasic-ng/commit/0e1fd2f7c92699d2c85a1c769d9a4dd42ea4bafb))
* complete macOS arm64 support with old makefile ([a8af82c](https://github.com/metaneutrons/freebasic-ng/commit/a8af82c92f5d673c18a8e70b437e5835dcc2b1a6))
* isolate Homebrew qualification taps ([#145](https://github.com/metaneutrons/freebasic-ng/issues/145)) ([5c9cd32](https://github.com/metaneutrons/freebasic-ng/commit/5c9cd32af4368de2ffd7b58bfff90185e8e151ce))
* libfb.a works cleanly without overrides! ([6eb67dc](https://github.com/metaneutrons/freebasic-ng/commit/6eb67dcefb4176eef6ad729ccd709a8437cee316))
* macOS arm64 support in makefile and linker driver ([19170da](https://github.com/metaneutrons/freebasic-ng/commit/19170daceff8a44d87913d3b24d218e0782c792b))
* **packaging:** disable LTO for AUR runtime ([#93](https://github.com/metaneutrons/freebasic-ng/issues/93)) ([adfa300](https://github.com/metaneutrons/freebasic-ng/commit/adfa3007ba73abbd378bb7c7f75f520a65b21195))
* **packaging:** install Debian linker development dependency ([#90](https://github.com/metaneutrons/freebasic-ng/issues/90)) ([2990bd1](https://github.com/metaneutrons/freebasic-ng/commit/2990bd1f39795f4eae1aa97ef09f8d368b273a9b))
* **packaging:** preserve AUR runtime static libraries ([#91](https://github.com/metaneutrons/freebasic-ng/issues/91)) ([6d1c1ac](https://github.com/metaneutrons/freebasic-ng/commit/6d1c1ac6cbe52c735ee59af1c8604916dd2c9036))
* **packaging:** retain AUR runtime static libraries ([#92](https://github.com/metaneutrons/freebasic-ng/issues/92)) ([f167965](https://github.com/metaneutrons/freebasic-ng/commit/f1679657cfd78a70bd90f98f1efb39a33380e42b))
* **packaging:** satisfy Homebrew formula audit ([#94](https://github.com/metaneutrons/freebasic-ng/issues/94)) ([4874ea9](https://github.com/metaneutrons/freebasic-ng/commit/4874ea940dc9aae272694a7e00e531fa5bdc5cb0))
* preserve single acos constant evaluation ([#121](https://github.com/metaneutrons/freebasic-ng/issues/121)) ([8ee7147](https://github.com/metaneutrons/freebasic-ng/commit/8ee7147a2626962d2d79334faad73828213c010d))
* qualify preceding release assets ([#143](https://github.com/metaneutrons/freebasic-ng/issues/143)) ([32aadcb](https://github.com/metaneutrons/freebasic-ng/commit/32aadcbd9b11c8b1c4c3eba5c8a32a7c5980d138))
* rebuild Darwin bootstrap compiler from generated sources ([#123](https://github.com/metaneutrons/freebasic-ng/issues/123)) ([1275772](https://github.com/metaneutrons/freebasic-ng/commit/1275772fa0f1d4d76dc28dd73be153a8de52fe9e))
* **release:** align compiler version with release metadata ([#86](https://github.com/metaneutrons/freebasic-ng/issues/86)) ([da8d4c2](https://github.com/metaneutrons/freebasic-ng/commit/da8d4c21f6fa78a4b15172af1b9c7df0143c74b7))
* **release:** annotate version metadata for release please ([#77](https://github.com/metaneutrons/freebasic-ng/issues/77)) ([b9b7420](https://github.com/metaneutrons/freebasic-ng/commit/b9b7420e00cce7f980f2b75dc2bd9039bf090581))
* **release:** create valid Windows ZIP archives ([#78](https://github.com/metaneutrons/freebasic-ng/issues/78)) ([3e72c5e](https://github.com/metaneutrons/freebasic-ng/commit/3e72c5e6f9a15ac97c8d4bcecae8a55ebac00794))
* **release:** exclude checksum inventory from itself ([#84](https://github.com/metaneutrons/freebasic-ng/issues/84)) ([2eb2d8f](https://github.com/metaneutrons/freebasic-ng/commit/2eb2d8f70d49cdb7462ebfa943a703004c58dd1b))
* **release:** extract Windows ZIP archives with zipfile ([#80](https://github.com/metaneutrons/freebasic-ng/issues/80)) ([acf4ede](https://github.com/metaneutrons/freebasic-ng/commit/acf4eded46d959424485e99419cedeb1564b3dd0))
* **release:** preserve Homebrew version during qualification ([#96](https://github.com/metaneutrons/freebasic-ng/issues/96)) ([26ab191](https://github.com/metaneutrons/freebasic-ng/commit/26ab19198eb2e74a5940430607b3a42329515270))
* **release:** sign Windows ARM archive in candidate job ([#82](https://github.com/metaneutrons/freebasic-ng/issues/82)) ([113ad12](https://github.com/metaneutrons/freebasic-ng/commit/113ad1210267f21381c9ac8c863cca18e7441040))
* **release:** update compiler version in release PRs ([#76](https://github.com/metaneutrons/freebasic-ng/issues/76)) ([636661b](https://github.com/metaneutrons/freebasic-ng/commit/636661bf93ea26a94bba73fcf51700139110378e))
* **release:** use canonical AUR RPC endpoint ([#98](https://github.com/metaneutrons/freebasic-ng/issues/98)) ([8d5366b](https://github.com/metaneutrons/freebasic-ng/commit/8d5366bb88d3e8cae4f36026fd98373d44ff1a19))
* repair Darwin ARM cva_list and native CMake build ([#120](https://github.com/metaneutrons/freebasic-ng/issues/120)) ([4ccb6cd](https://github.com/metaneutrons/freebasic-ng/commit/4ccb6cd9fc4d1512ecc7509f05f6e4e9c6c1594a))
* skip signals and thread init on AmigaOS ([c0812ab](https://github.com/metaneutrons/freebasic-ng/commit/c0812abcea98949f2e2913057fc32e62bfba32c5))

## [1.23.2](https://github.com/metaneutrons/freebasic-ng/compare/v1.23.1...v1.23.2) (2026-09-13)


### Bug Fixes

* isolate Homebrew qualification taps ([#145](https://github.com/metaneutrons/freebasic-ng/issues/145)) ([5c9cd32](https://github.com/metaneutrons/freebasic-ng/commit/5c9cd32af4368de2ffd7b58bfff90185e8e151ce))

## [1.23.1](https://github.com/metaneutrons/freebasic-ng/compare/v1.23.0...v1.23.1) (2026-09-13)


### Bug Fixes

* qualify preceding release assets ([#143](https://github.com/metaneutrons/freebasic-ng/issues/143)) ([32aadcb](https://github.com/metaneutrons/freebasic-ng/commit/32aadcbd9b11c8b1c4c3eba5c8a32a7c5980d138))

## [1.23.0](https://github.com/metaneutrons/freebasic-ng/compare/v1.22.3...v1.23.0) (2026-09-13)


### Features

* **amiga:** add m68k runtime smoke coverage ([#100](https://github.com/metaneutrons/freebasic-ng/issues/100)) ([a6fa98c](https://github.com/metaneutrons/freebasic-ng/commit/a6fa98c77bf7dd6033c9278a115140fc6ed0d807)), closes [#67](https://github.com/metaneutrons/freebasic-ng/issues/67) [#68](https://github.com/metaneutrons/freebasic-ng/issues/68)
* replace generated bootstrap C with verified seeds ([#140](https://github.com/metaneutrons/freebasic-ng/issues/140)) ([8cc25c3](https://github.com/metaneutrons/freebasic-ng/commit/8cc25c3662e75579a7e331edc7519e265f0933ea))


### Bug Fixes

* preserve single acos constant evaluation ([#121](https://github.com/metaneutrons/freebasic-ng/issues/121)) ([8ee7147](https://github.com/metaneutrons/freebasic-ng/commit/8ee7147a2626962d2d79334faad73828213c010d))
* rebuild Darwin bootstrap compiler from generated sources ([#123](https://github.com/metaneutrons/freebasic-ng/issues/123)) ([1275772](https://github.com/metaneutrons/freebasic-ng/commit/1275772fa0f1d4d76dc28dd73be153a8de52fe9e))
* repair Darwin ARM cva_list and native CMake build ([#120](https://github.com/metaneutrons/freebasic-ng/issues/120)) ([4ccb6cd](https://github.com/metaneutrons/freebasic-ng/commit/4ccb6cd9fc4d1512ecc7509f05f6e4e9c6c1594a))

## [1.22.3](https://github.com/metaneutrons/freebasic-ng/compare/v1.22.2...v1.22.3) (2026-09-12)


### Bug Fixes

* **release:** use canonical AUR RPC endpoint ([#98](https://github.com/metaneutrons/freebasic-ng/issues/98)) ([8d5366b](https://github.com/metaneutrons/freebasic-ng/commit/8d5366bb88d3e8cae4f36026fd98373d44ff1a19))

## [1.22.2](https://github.com/metaneutrons/freebasic-ng/compare/v1.22.1...v1.22.2) (2026-09-12)


### Bug Fixes

* **release:** preserve Homebrew version during qualification ([#96](https://github.com/metaneutrons/freebasic-ng/issues/96)) ([26ab191](https://github.com/metaneutrons/freebasic-ng/commit/26ab19198eb2e74a5940430607b3a42329515270))

## [1.22.1](https://github.com/metaneutrons/freebasic-ng/compare/v1.22.0...v1.22.1) (2026-09-11)


### Bug Fixes

* **packaging:** satisfy Homebrew formula audit ([#94](https://github.com/metaneutrons/freebasic-ng/issues/94)) ([4874ea9](https://github.com/metaneutrons/freebasic-ng/commit/4874ea940dc9aae272694a7e00e531fa5bdc5cb0))

## [1.22.0](https://github.com/metaneutrons/freebasic-ng/compare/v1.21.4...v1.22.0) (2026-09-11)


### Features

* 68000 support - FreeBASIC runs on A500/A600/A1000! ([bd1ee0a](https://github.com/metaneutrons/freebasic-ng/commit/bd1ee0a9da045b1854b408c08e631117183fddce))
* add Amiga/AROS/MorphOS/AmigaOS4 target definitions ([a48a0cb](https://github.com/metaneutrons/freebasic-ng/commit/a48a0cb60789a09f35debd638fcc40a8e8431c58))
* add default libraries for Amiga targets ([e917dc4](https://github.com/metaneutrons/freebasic-ng/commit/e917dc48a632f8fbb0fb66117f52c8d633782017))
* add shell completion scripts ([5714d10](https://github.com/metaneutrons/freebasic-ng/commit/5714d10adb21ba0d5d65d7d497ac32f509bb95ff))
* add shell completion scripts ([7f08314](https://github.com/metaneutrons/freebasic-ng/commit/7f083147fa57db4feafc6c2ea9fdd9662997ea05))
* all AmigaOS libraries - 923 functions in 48 .bi files ([5ebd461](https://github.com/metaneutrons/freebasic-ng/commit/5ebd4612d39fb06ded9f9f5499bc6ebf46fc676e))
* AmigaOS graphics - Screen/Pset/Line via intuition+graphics.library ([6590b0a](https://github.com/metaneutrons/freebasic-ng/commit/6590b0a3cb5b6a40a46347b38ac2366398c51827))
* AmigaOS m68k rtlib port - Hello World works ([5be6cf2](https://github.com/metaneutrons/freebasic-ng/commit/5be6cf23bd2e595c3c2ecd74dd2f5d7dfd4902b1))
* complete Amiga build pipeline with vamos testing ([17b54d3](https://github.com/metaneutrons/freebasic-ng/commit/17b54d3f71d19d2bc1254d00b4815692a0d13d29))
* complete Amiga target support in compiler ([3b75ada](https://github.com/metaneutrons/freebasic-ng/commit/3b75ada542f8ffa6b7133ba9ed152c6ce5550770))
* File I/O and Input for AmigaOS ([f8026c5](https://github.com/metaneutrons/freebasic-ng/commit/f8026c522a7e62639a0f539b9bf73c4691253e33))
* Float support and improved Input for AmigaOS ([493063e](https://github.com/metaneutrons/freebasic-ng/commit/493063e6aa8f33358383492e0efc3293a7be1587))
* FreeBASIC headers for AmigaOS APIs (.bi files) ([bf4c6aa](https://github.com/metaneutrons/freebasic-ng/commit/bf4c6aab6280050d1d0f4be752b4f962d2209be6))
* FreeBASIC Print works on AmigaOS m68k! ([45d0917](https://github.com/metaneutrons/freebasic-ng/commit/45d09179d8eea605ad55bf24889ad04332aa0e6c))
* full FreeBASIC runtime for AmigaOS - loops, strings, math work! ([50aa5a0](https://github.com/metaneutrons/freebasic-ng/commit/50aa5a0d1216105a1696f681430f28b46a96d106))
* full libfb.a works on AmigaOS + Sleep/Timer ([9bb6929](https://github.com/metaneutrons/freebasic-ng/commit/9bb6929c60eaebca8e7beb79f4f144fff0efc255))
* **packaging:** generate distribution channel metadata ([#88](https://github.com/metaneutrons/freebasic-ng/issues/88)) ([528545d](https://github.com/metaneutrons/freebasic-ng/commit/528545d7876e12136028f50cc914359a297603cd))
* soft-float support for 68020 without FPU ([1b130fc](https://github.com/metaneutrons/freebasic-ng/commit/1b130fcda229ca21db45a0a4637c2880ddc59d7c))
* verify Tier 1 CMake host builds ([#74](https://github.com/metaneutrons/freebasic-ng/issues/74)) ([d9d75e3](https://github.com/metaneutrons/freebasic-ng/commit/d9d75e393f95c4c046cf6c5ce18ba3df45abe2e5)), closes [#60](https://github.com/metaneutrons/freebasic-ng/issues/60) [#61](https://github.com/metaneutrons/freebasic-ng/issues/61)


### Bug Fixes

* address all upstream PR [#472](https://github.com/metaneutrons/freebasic-ng/issues/472) review findings ([0b28031](https://github.com/metaneutrons/freebasic-ng/commit/0b2803195eda9fabdd50ca9206711d87023c6836))
* address upstream review findings for Amiga port ([0e1fd2f](https://github.com/metaneutrons/freebasic-ng/commit/0e1fd2f7c92699d2c85a1c769d9a4dd42ea4bafb))
* complete macOS arm64 support with old makefile ([a8af82c](https://github.com/metaneutrons/freebasic-ng/commit/a8af82c92f5d673c18a8e70b437e5835dcc2b1a6))
* libfb.a works cleanly without overrides! ([6eb67dc](https://github.com/metaneutrons/freebasic-ng/commit/6eb67dcefb4176eef6ad729ccd709a8437cee316))
* macOS arm64 support in makefile and linker driver ([19170da](https://github.com/metaneutrons/freebasic-ng/commit/19170daceff8a44d87913d3b24d218e0782c792b))
* **packaging:** disable LTO for AUR runtime ([#93](https://github.com/metaneutrons/freebasic-ng/issues/93)) ([adfa300](https://github.com/metaneutrons/freebasic-ng/commit/adfa3007ba73abbd378bb7c7f75f520a65b21195))
* **packaging:** install Debian linker development dependency ([#90](https://github.com/metaneutrons/freebasic-ng/issues/90)) ([2990bd1](https://github.com/metaneutrons/freebasic-ng/commit/2990bd1f39795f4eae1aa97ef09f8d368b273a9b))
* **packaging:** preserve AUR runtime static libraries ([#91](https://github.com/metaneutrons/freebasic-ng/issues/91)) ([6d1c1ac](https://github.com/metaneutrons/freebasic-ng/commit/6d1c1ac6cbe52c735ee59af1c8604916dd2c9036))
* **packaging:** retain AUR runtime static libraries ([#92](https://github.com/metaneutrons/freebasic-ng/issues/92)) ([f167965](https://github.com/metaneutrons/freebasic-ng/commit/f1679657cfd78a70bd90f98f1efb39a33380e42b))
* **release:** align compiler version with release metadata ([#86](https://github.com/metaneutrons/freebasic-ng/issues/86)) ([da8d4c2](https://github.com/metaneutrons/freebasic-ng/commit/da8d4c21f6fa78a4b15172af1b9c7df0143c74b7))
* **release:** annotate version metadata for release please ([#77](https://github.com/metaneutrons/freebasic-ng/issues/77)) ([b9b7420](https://github.com/metaneutrons/freebasic-ng/commit/b9b7420e00cce7f980f2b75dc2bd9039bf090581))
* **release:** create valid Windows ZIP archives ([#78](https://github.com/metaneutrons/freebasic-ng/issues/78)) ([3e72c5e](https://github.com/metaneutrons/freebasic-ng/commit/3e72c5e6f9a15ac97c8d4bcecae8a55ebac00794))
* **release:** exclude checksum inventory from itself ([#84](https://github.com/metaneutrons/freebasic-ng/issues/84)) ([2eb2d8f](https://github.com/metaneutrons/freebasic-ng/commit/2eb2d8f70d49cdb7462ebfa943a703004c58dd1b))
* **release:** extract Windows ZIP archives with zipfile ([#80](https://github.com/metaneutrons/freebasic-ng/issues/80)) ([acf4ede](https://github.com/metaneutrons/freebasic-ng/commit/acf4eded46d959424485e99419cedeb1564b3dd0))
* **release:** sign Windows ARM archive in candidate job ([#82](https://github.com/metaneutrons/freebasic-ng/issues/82)) ([113ad12](https://github.com/metaneutrons/freebasic-ng/commit/113ad1210267f21381c9ac8c863cca18e7441040))
* **release:** update compiler version in release PRs ([#76](https://github.com/metaneutrons/freebasic-ng/issues/76)) ([636661b](https://github.com/metaneutrons/freebasic-ng/commit/636661bf93ea26a94bba73fcf51700139110378e))
* skip signals and thread init on AmigaOS ([c0812ab](https://github.com/metaneutrons/freebasic-ng/commit/c0812abcea98949f2e2913057fc32e62bfba32c5))

## [1.21.4](https://github.com/metaneutrons/freebasic-ng/compare/freebasic-ng-v1.21.3...freebasic-ng-v1.21.4) (2026-09-11)


### Bug Fixes

* **release:** exclude checksum inventory from itself ([#84](https://github.com/metaneutrons/freebasic-ng/issues/84)) ([2eb2d8f](https://github.com/metaneutrons/freebasic-ng/commit/2eb2d8f70d49cdb7462ebfa943a703004c58dd1b))

## [1.21.3](https://github.com/metaneutrons/freebasic-ng/compare/freebasic-ng-v1.21.2...freebasic-ng-v1.21.3) (2026-09-11)


### Bug Fixes

* **release:** sign Windows ARM archive in candidate job ([#82](https://github.com/metaneutrons/freebasic-ng/issues/82)) ([113ad12](https://github.com/metaneutrons/freebasic-ng/commit/113ad1210267f21381c9ac8c863cca18e7441040))

## [1.21.2](https://github.com/metaneutrons/freebasic-ng/compare/freebasic-ng-v1.21.1...freebasic-ng-v1.21.2) (2026-09-11)


### Bug Fixes

* **release:** extract Windows ZIP archives with zipfile ([#80](https://github.com/metaneutrons/freebasic-ng/issues/80)) ([acf4ede](https://github.com/metaneutrons/freebasic-ng/commit/acf4eded46d959424485e99419cedeb1564b3dd0))

## [1.21.1](https://github.com/metaneutrons/freebasic-ng/compare/freebasic-ng-v1.21.0...freebasic-ng-v1.21.1) (2026-09-11)


### Bug Fixes

* **release:** create valid Windows ZIP archives ([#78](https://github.com/metaneutrons/freebasic-ng/issues/78)) ([3e72c5e](https://github.com/metaneutrons/freebasic-ng/commit/3e72c5e6f9a15ac97c8d4bcecae8a55ebac00794))

## [1.21.0](https://github.com/metaneutrons/freebasic-ng/compare/freebasic-ng-v1.20.0...freebasic-ng-v1.21.0) (2026-09-11)


### Features

* 68000 support - FreeBASIC runs on A500/A600/A1000! ([bd1ee0a](https://github.com/metaneutrons/freebasic-ng/commit/bd1ee0a9da045b1854b408c08e631117183fddce))
* add Amiga/AROS/MorphOS/AmigaOS4 target definitions ([a48a0cb](https://github.com/metaneutrons/freebasic-ng/commit/a48a0cb60789a09f35debd638fcc40a8e8431c58))
* add default libraries for Amiga targets ([e917dc4](https://github.com/metaneutrons/freebasic-ng/commit/e917dc48a632f8fbb0fb66117f52c8d633782017))
* add shell completion scripts ([5714d10](https://github.com/metaneutrons/freebasic-ng/commit/5714d10adb21ba0d5d65d7d497ac32f509bb95ff))
* add shell completion scripts ([7f08314](https://github.com/metaneutrons/freebasic-ng/commit/7f083147fa57db4feafc6c2ea9fdd9662997ea05))
* all AmigaOS libraries - 923 functions in 48 .bi files ([5ebd461](https://github.com/metaneutrons/freebasic-ng/commit/5ebd4612d39fb06ded9f9f5499bc6ebf46fc676e))
* AmigaOS graphics - Screen/Pset/Line via intuition+graphics.library ([6590b0a](https://github.com/metaneutrons/freebasic-ng/commit/6590b0a3cb5b6a40a46347b38ac2366398c51827))
* AmigaOS m68k rtlib port - Hello World works ([5be6cf2](https://github.com/metaneutrons/freebasic-ng/commit/5be6cf23bd2e595c3c2ecd74dd2f5d7dfd4902b1))
* complete Amiga build pipeline with vamos testing ([17b54d3](https://github.com/metaneutrons/freebasic-ng/commit/17b54d3f71d19d2bc1254d00b4815692a0d13d29))
* complete Amiga target support in compiler ([3b75ada](https://github.com/metaneutrons/freebasic-ng/commit/3b75ada542f8ffa6b7133ba9ed152c6ce5550770))
* File I/O and Input for AmigaOS ([f8026c5](https://github.com/metaneutrons/freebasic-ng/commit/f8026c522a7e62639a0f539b9bf73c4691253e33))
* Float support and improved Input for AmigaOS ([493063e](https://github.com/metaneutrons/freebasic-ng/commit/493063e6aa8f33358383492e0efc3293a7be1587))
* FreeBASIC headers for AmigaOS APIs (.bi files) ([bf4c6aa](https://github.com/metaneutrons/freebasic-ng/commit/bf4c6aab6280050d1d0f4be752b4f962d2209be6))
* FreeBASIC Print works on AmigaOS m68k! ([45d0917](https://github.com/metaneutrons/freebasic-ng/commit/45d09179d8eea605ad55bf24889ad04332aa0e6c))
* full FreeBASIC runtime for AmigaOS - loops, strings, math work! ([50aa5a0](https://github.com/metaneutrons/freebasic-ng/commit/50aa5a0d1216105a1696f681430f28b46a96d106))
* full libfb.a works on AmigaOS + Sleep/Timer ([9bb6929](https://github.com/metaneutrons/freebasic-ng/commit/9bb6929c60eaebca8e7beb79f4f144fff0efc255))
* soft-float support for 68020 without FPU ([1b130fc](https://github.com/metaneutrons/freebasic-ng/commit/1b130fcda229ca21db45a0a4637c2880ddc59d7c))
* verify Tier 1 CMake host builds ([#74](https://github.com/metaneutrons/freebasic-ng/issues/74)) ([d9d75e3](https://github.com/metaneutrons/freebasic-ng/commit/d9d75e393f95c4c046cf6c5ce18ba3df45abe2e5)), closes [#60](https://github.com/metaneutrons/freebasic-ng/issues/60) [#61](https://github.com/metaneutrons/freebasic-ng/issues/61)


### Bug Fixes

* address all upstream PR [#472](https://github.com/metaneutrons/freebasic-ng/issues/472) review findings ([0b28031](https://github.com/metaneutrons/freebasic-ng/commit/0b2803195eda9fabdd50ca9206711d87023c6836))
* address upstream review findings for Amiga port ([0e1fd2f](https://github.com/metaneutrons/freebasic-ng/commit/0e1fd2f7c92699d2c85a1c769d9a4dd42ea4bafb))
* complete macOS arm64 support with old makefile ([a8af82c](https://github.com/metaneutrons/freebasic-ng/commit/a8af82c92f5d673c18a8e70b437e5835dcc2b1a6))
* libfb.a works cleanly without overrides! ([6eb67dc](https://github.com/metaneutrons/freebasic-ng/commit/6eb67dcefb4176eef6ad729ccd709a8437cee316))
* macOS arm64 support in makefile and linker driver ([19170da](https://github.com/metaneutrons/freebasic-ng/commit/19170daceff8a44d87913d3b24d218e0782c792b))
* **release:** annotate version metadata for release please ([#77](https://github.com/metaneutrons/freebasic-ng/issues/77)) ([b9b7420](https://github.com/metaneutrons/freebasic-ng/commit/b9b7420e00cce7f980f2b75dc2bd9039bf090581))
* **release:** update compiler version in release PRs ([#76](https://github.com/metaneutrons/freebasic-ng/issues/76)) ([636661b](https://github.com/metaneutrons/freebasic-ng/commit/636661bf93ea26a94bba73fcf51700139110378e))
* skip signals and thread init on AmigaOS ([c0812ab](https://github.com/metaneutrons/freebasic-ng/commit/c0812abcea98949f2e2913057fc32e62bfba32c5))

## [1.10.2](https://github.com/metaneutrons/fbc/compare/1.10.1...v1.10.2) (2026-05-09)

### Features

* CMake build system with cross-platform bootstrap
* macOS Apple Silicon (arm64) support
* Automatic clang computed-goto compatibility
* GitHub Actions CI for Linux, macOS, Windows
* Pre-generated bootstrap C sources for linux-x86_64, linux-aarch64, win64
