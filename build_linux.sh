#!/bin/bash
export CMAKE_POLICY_VERSION_MINIMUM=3.5
# Check and create build directory
if [ -d "build" ]; then
  cd build
else
  mkdir build && cd build
fi

# Run Conan install for Debug and Release
conan install .. --output-folder=. --build=missing -s arch=x86_64 -s build_type=Debug
if [ $? -ne 0 ]; then
  cd ..
  echo "Error Compilation"
  read -p "Press enter to continue"
  exit 1
fi

conan install .. --output-folder=. --build=missing -s arch=x86_64 -s build_type=Release
if [ $? -ne 0 ]; then
  cd ..
  echo "Error Compilation"
  read -p "Press enter to continue"
  exit 1
fi

# Run CMake
cmake .. -G "Unix Makefiles"
if [ $? -ne 0 ]; then
  cd ..
  echo "Error Compilation"
  read -p "Press enter to continue"
  exit 1
fi

# Build both configurations
cmake --build . --config Debug
if [ $? -ne 0 ]; then
  cd ..
  echo "Error Compilation"
  read -p "Press enter to continue"
  exit 1
fi

cmake --build . --config Release
if [ $? -ne 0 ]; then
  cd ..
  echo "Error Compilation"
  read -p "Press enter to continue"
  exit 1
fi

# Check for makensis and run if available
if command -v makensis &> /dev/null; then
  makensis ../samples/unreal/nsis/install.nsi
fi

cd ..
echo "Success Compilation"
read -p "Press enter to continue"