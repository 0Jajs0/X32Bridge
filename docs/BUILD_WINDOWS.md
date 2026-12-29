# Windows development and build guide

## Status

This is a forward-looking build plan, not a verified build recipe. No
application source or build target exists yet. Toolchain and dependency
versions have intentionally not been selected or pinned before checking the
actual Windows environment, ASIO driver, GUI choice, and licensing.

## Expected environment

- Windows 11 x64.
- A supported Microsoft Visual C++ toolchain with C++20 support.
- CMake with a compatible Visual Studio generator.
- Git.
- Behringer X-USB card and vendor X-USB ASIO driver installed on the target PC.
- Qt 6 is the proposed GUI toolkit; exact components, version, and distribution
  are not selected.
- Steinberg ASIO SDK use or another suitable ASIO interface layer must be
  reviewed for availability and license terms before adoption. The vendor
  driver is installed separately and is not bundled as an application
  dependency by this milestone.

Do not interpret the list as confirmation that any particular compiler,
driver, CMake, Qt, or SDK version works. Record selected versions and
installation source after they are tested.

## Driver and hardware prerequisites

1. Confirm that the X-USB card is installed, recognized, and available to the
   Behringer ASIO driver.
2. Install the vendor driver appropriate for the actual X-USB and Windows
   environment; record driver version and channel/format capabilities.
3. Verify the X32 Card Out and ASIO channel mapping using
   [AUDIO_ROUTING.md](AUDIO_ROUTING.md). Do not begin app integration with
   assumed channel numbers.
4. Confirm that the driver/device can run at 48 kHz and determine supported
   sample types and ASIO buffer sizes. A failure to support a starting value
   requires a documented decision, not silent format substitution.
5. Confirm Windows firewall and router allow local unicast traffic between the
   PC and tablet.

## Dependency and version selection

Before implementation, establish and document a tested toolchain baseline:

- Choose and verify a CMake minimum/generator and compiler version.
- Choose whether Qt 6 is needed for the first usable prototype; if so, select
  the required modules and supported distribution.
- Select an ASIO integration approach only after reviewing SDK access,
  redistribution constraints, and the X-USB driver's behavior.
- Avoid vendoring the vendor driver or unnecessary runtime libraries.
- Do not add packages without checking their source, license, version, and
  platform support.

`CMakeLists.txt` is intentionally only a project declaration during this
documentation milestone. It has no application targets or selected CMake
minimum; it is not yet a claim that the application can be built.

## Future build flow

Once a tested toolchain baseline and application targets are added:

1. Open a Visual Studio Developer PowerShell matching the selected compiler.
2. Configure a build directory with CMake and the matching Visual Studio
   generator/architecture.
3. Build the selected configuration with CMake.
4. Run available unit/protocol tests through the configured test runner.
5. On hardware, verify ASIO enumeration, source mapping, capture, and
   transmission using `TEST_PLAN.md`.

Exact configure/build commands should be added here when the project chooses
and verifies its CMake and generator versions; do not publish commands that
imply an untested dependency baseline.

## Repository hygiene

Keep build directories, generated Visual Studio/Qt files, binaries, local
settings, and logs out of version control. `.gitignore` covers common CMake,
Visual Studio, Qt-generated, IDE, and local configuration artifacts. Commit
only portable project configuration and source/documentation.
