# Unicode to Bijoy Converter

A fast and lightweight Windows desktop application written in C++ (Win32 API) to convert Bengali text between Unicode and Bijoy (SutonnyMJ) encoding formats.

## Features
- **Two-way Conversion**: Convert Unicode text to Bijoy, or Bijoy text back to Unicode.
- **Native Windows UI**: Clean and fast interface built using pure Win32 API and Common Controls.
- **Copy & Clear**: Quick buttons to copy output directly to the clipboard or clear input fields.
- **Custom Fonts**: Pre-packaged with SutonnyMJ font for accurate visual preview of Bijoy encoded text.
- **Zero Dependencies**: A standalone `.exe` that does not require .NET framework or other runtimes.

## Getting Started

### Prerequisites
- Windows OS (64-bit recommended)
- To build from source: Microsoft Visual Studio (MSVC) with Desktop development with C++ workload.

### Building from Source

You can build the project using the provided batch script or CMake.

**Using the batch script:**
1. Open a "x64 Native Tools Command Prompt for VS 2022" (or run from a regular terminal if VS paths are set).
2. Run `build.bat`.
3. The compiled executable will be located at `build/UnicodeToBijoy.exe`.

**Using CMake:**
```sh
mkdir build
cd build
cmake ..
cmake --build . --config Release
```

### Installation

For end-users, an NSIS installer script is provided in the `installer/` directory.

## License
Please check the `assets/LICENSE.txt` file for licensing information.
