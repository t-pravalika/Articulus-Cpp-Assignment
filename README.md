# Articulus C++ Assignment

## Project

Native C++ / OpenGL / GLUT Win32 assignment implementation.

## Build

1. Install Visual Studio 2022 Build Tools with Desktop development with C++.
2. Open `Articulus_Cpp_Assignment.sln` or `Assignment/Assignment.vcxproj` in Visual Studio.
3. Select `Debug | Win32`.
4. Build with `Build > Build Solution`.

Command Prompt build:

```bat
cd /d <folder>\Articulus_Cpp_Assignment\Assignment
msbuild Assignment.vcxproj /t:Rebuild /p:Configuration=Debug /p:Platform=Win32
```

Ensure `glut32.dll` is beside `Assignment.exe`. A runnable copy is provided in `Binaries/Debug/`.

## Run

Double-click `Binaries/Debug/Assignment.exe`, or run:

```bat
cd /d <folder>\Binaries\Debug
Assignment.exe
```

## Controls

- `1`: Circle Rasterization mode.
- Drag with the left mouse button: draw and preview a circle; release to finalize.
- `2`: Best-Fit Circle selection mode.
- Left mouse click: select or deselect the nearest grid point.
- `G`: calculate the least-squares fitted circle.
- `C`: clear selections and remove fitted/rasterized results.
- `Esc`: exit.

## Problem 1: Circle Rasterization

The program creates 20 columns by 20 rows, totaling 400 points. Each mouse-down position is retained as the exact circle center. Mouse motion calculates and previews Euclidean radius. Mouse release passes the finalized radius to `CircleRasterizer`, which calculates radial error for every grid point and selects points within 58 percent of grid spacing. If no point meets tolerance, the nearest point is used. The blue original circle is drawn at thick width; inner and outer circles use minimum and maximum selected-point distances and are drawn in red.

## Problem 2: Best-Fit Circle

`CircleFitter` receives selected grid coordinates, performs algebraic least-squares fitting using centered coordinates, constructs 3 by 3 normal equations, and solves them with Gaussian elimination and partial pivoting. The implementation rejects fewer than three points, repeated points, collinear points, rank-deficient systems, invalid radius values, and non-finite values.

## Files

- `Assignment/`: Visual Studio project and C++/GLUT source files.
- `Binaries/Debug/`: runnable Win32 executable and GLUT DLL.
- `Documentation/Screenshots/`: genuine captured application states.
- `Documentation/Testing_Report.md`: verified build and test results.
