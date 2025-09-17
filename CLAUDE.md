## 如何构建
该项目windows下如build_windows.bat脚本中所示进行构建
1. 新建build目录，或者重建build目录，或者使用现有的build目录，cd build进入
2. conan install .. --output-folder=. --build=missing -s arch=x86_64 -s build_type=Debug 安装conan的debug依赖
3. conan install .. --output-folder=. --build=missing -s arch=x86_64 -s build_type=Release 安装conan的release依赖
4. cmake .. -G "Visual Studio 17" -DCMAKE_TOOLCHAIN_FILE=build/generators/conan_toolchain.cmake 从cmake生成vs的构建文件
5. cmake --build . --config Debug 构建debug版本