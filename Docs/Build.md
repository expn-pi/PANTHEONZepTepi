# Build

## Rider project

Decisions, unless marked:
- It is a native C++ console project, made with Rider's Native C++ template, with the `.sln` and the `.vcxproj` in the root of the working folder, out of git. It is in the root because the program opens the `Homem`, `Mulher` and `Arquivos` folders through relative paths, and Rider runs the program from the project's folder (fact).
- It is a console project because `main.cpp` starts at `main`, not at `WinMain` (fact).
- The code is compiled as C++20. That option is only in the Debug | Win32 configuration, the only one in use (fact).
- Every new code file must be added to the project by hand, in Rider, because the `.vcxproj` is out of git (fact).
- The toolset is v143, from Visual Studio 2022, and the Windows SDK is `10.0`, which points to the newest one installed (fact).
- For now, the configuration in use is Debug | Win32, 32-bit, as in 2004, to change fewer things. Rider created the run configuration as Debug | x64, and the solution configuration was switched to Debug | Win32. The x64 configurations exist but have not been tested (fact).
- SDL checks are off in the four configurations, because they turn into errors the warnings of functions such as `strcpy`, `sprintf` and `fopen`, which the code uses. The compiler has them off by default; it was the template that turned them on. Rider's Project Properties window does not show this option, so it was changed directly in the `.vcxproj` (fact).

## freeglut

Decisions, unless marked:
- It is freeglut 3.8.0, from the Visual Studio package of the songho.ca site (`freeglut-vc-3.8.0.zip`), unzipped into the `freeglut` folder, in the root, out of git. Building it with vcpkg was rejected, because it takes more work. The site does not say which Visual Studio built the package (fact).
- In the four configurations, the project points to `$(SolutionDir)freeglut\include`, in Additional Include Directories, and to `$(SolutionDir)freeglut\lib` in the Win32 configurations or `$(SolutionDir)freeglut\lib\x64` in the x64 ones, in Additional Library Directories.
- The name of the `.lib` does not need to go into the project: the freeglut header already asks for `freeglut.lib`, or for `freeglutd.lib` in Debug (fact).
- `freeglutd.dll` was copied by hand to the `Debug` folder, next to the `.exe`. Without it, the program closes with the code `-1073741515` (`0xC0000135`), of a DLL not found. To run in Release, `freeglut.dll` must go to the `Release` folder (fact).

## Linux

Facts:
- The program also builds and runs on 64-bit Linux, with GCC or Clang and the distribution's own freeglut. The command is `g++ -std=c++20 src/main.cpp -o main -lglut -lGLU -lGL -lm`, in the root of the repository.
- It also compiles for Windows with MinGW, in 32 and 64 bits, but it has not been run that way. macOS has not been tested.
- The last build on Linux was made on 2026-12-30, already with the avatar, the drawing and the files in classes. With MinGW, it was before the division into classes.
- With `-fsanitize=address -g` added to the Linux command, the program warns when it writes past the end of a variable. These errors may appear only on the author's computer, because Visual C++ arranges the memory in another way.

## Tests in Claude's session

Facts:
- The program runs on a virtual screen, with `Xvfb`, and `xdotool` makes the clicks.
- That screen has no anti-aliasing. A small library, loaded with `LD_PRELOAD`, solves this without changing the program: it replaces `glutSwapBuffers`, and draws with 4 samples, in a framebuffer, before sending the image to the window.
- The result was almost the same as that of the author's screen. Small gaps in the lines, such as in the middle of the chin, only appear in that environment, and are not the program's.
