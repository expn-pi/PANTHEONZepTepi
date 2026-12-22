# Build

## Rider project

Decisions, unless marked:
- It is a native C++ console project, made with Rider's Native C++ template, with the `.sln` and the `.vcxproj` in the root of the working folder, out of git. It is in the root because `CV14.c` opens the `Homem`, `Mulher` and `Arquivos` folders through relative paths, and Rider runs the program from the project's folder (fact).
- It is a console project because `CV14.c` starts at `main`, not at `WinMain` (fact).
- MSVC has no project of its own for C: it compiles `CV14.c` as C because of its extension (fact).
- The toolset is v143, from Visual Studio 2022, and the Windows SDK is `10.0`, which points to the newest one installed (fact).
- For now, the configuration in use is Debug | Win32, 32-bit, as in 2004, to change fewer things. Rider created the run configuration as Debug | x64, and the solution configuration was switched to Debug | Win32. The x64 configurations exist but have not been tested (fact).
- SDL checks are off in the four configurations, because they turn into errors the warnings of functions such as `strcpy`, `sprintf` and `fopen`, which `CV14.c` uses. The compiler has them off by default; it was the template that turned them on. Rider's Project Properties window does not show this option, so it was changed directly in the `.vcxproj` (fact).

## freeglut

Decisions, unless marked:
- It is freeglut 3.8.0, from the Visual Studio package of the songho.ca site (`freeglut-vc-3.8.0.zip`), unzipped into the `freeglut` folder, in the root, out of git. Building it with vcpkg was rejected, because it takes more work. The site does not say which Visual Studio built the package (fact).
- In the four configurations, the project points to `$(SolutionDir)freeglut\include`, in Additional Include Directories, and to `$(SolutionDir)freeglut\lib` in the Win32 configurations or `$(SolutionDir)freeglut\lib\x64` in the x64 ones, in Additional Library Directories.
- The name of the `.lib` does not need to go into the project: the freeglut header already asks for `freeglut.lib`, or for `freeglutd.lib` in Debug (fact).
- `freeglutd.dll` was copied by hand to the `Debug` folder, next to the `.exe`. Without it, the program closes with the code `-1073741515` (`0xC0000135`), of a DLL not found. To run in Release, `freeglut.dll` must go to the `Release` folder (fact).

## Linux

Facts:
- `CV14.c` also builds and runs on 64-bit Linux, with GCC or Clang and the distribution's own freeglut, after four adjustments, which are still to be made in the repository (see `Docs/Pending.md`):
  1. In the `#include`, `gl/glut.h` becomes `GL/glut.h`, because Linux distinguishes upper and lower case.
  2. The 18 `Calça` files become `Calca`, in their names and in the two calls that load them. On Linux, the `ç` of the file names is in UTF-8, and that of the code, in Latin-1. The program does not find the files and crashes when it opens.
  3. `Grupo` goes from 10 to 20 positions, because "Corpo-Virtual" does not fit in it. With optimization, GCC concludes that this name never appears there, and the Abrir and Salvar buttons disappear.
  4. The five functions passed to `gluTessCallback` get a type cast, required by GCC 14 and Clang 16 and later.
- With the adjustments, the command is `gcc CV14.c -o CV14 -lglut -lGLU -lGL -lm`, in the root of the repository.
- The adjusted program also compiles for Windows with MinGW, in 32 and 64 bits, but it has not been run that way. macOS has not been tested.
