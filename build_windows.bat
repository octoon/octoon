set CMAKE_POLICY_VERSION_MINIMUM=3.5

if exist build (
  cd build
) else (
  mkdir build && cd build
)

:: Install dependencies for both Debug and Release configurations
conan install .. --output-folder=. --build=missing -s arch=x86_64 -s build_type=Debug
conan install .. --output-folder=. --build=missing -s arch=x86_64 -s build_type=Release

if %errorlevel% == 0 (
  :: Configure CMake with the toolchain file
  cmake .. -G "Visual Studio 17" -DCMAKE_TOOLCHAIN_FILE=build/generators/conan_toolchain.cmake
) else (
  goto ExitLabelFailure
)

if %errorlevel% == 0 (
  :: Build both configurations
  cmake --build . --config Debug
  cmake --build . --config Release
) else (
  goto ExitLabelFailure
)

if %errorlevel% == 0 (
  where makensis
  if %errorlevel% == 0 (
    makensis ../samples/unreal/nsis/install.nsi
  )
) else (
  goto ExitLabelFailure
)

:ExitLabelSuccess
cd ..
echo Success Compilation
goto EndLabel

:ExitLabelFailure
cd ..
echo Error Compilation
goto EndLabel

:EndLabel
pause