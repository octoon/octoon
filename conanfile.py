import os
from conan import ConanFile
from conan.tools.cmake import cmake_layout
from conan.tools.cmake import CMakeToolchain
from conan.tools.files import copy


class OctoonConan(ConanFile):
    name = "octoon"
    version = "1.0"
    settings = "os", "compiler", "build_type", "arch"
    generators = "CMakeToolchain", "CMakeDeps"

    def requirements(self):

        self.requires("bullet3/3.24")
        self.requires("physx/4.1.1")
        self.requires("nvcloth/1.1.6")
        self.requires("box2d/3.1.0")
    
        self.requires("zlib/1.3.1")
        self.requires("libjpeg/9e")
        self.requires("libpng/1.6.37")
        self.requires("vorbis/1.3.7")
        self.requires("libcurl/7.82.0")
        self.requires("freetype/2.13.2")
        self.requires("glew/2.2.0")
        self.requires("alembic/1.8.3")
        self.requires("tinyobjloader/1.0.6")
        self.requires("libiconv/1.17")
        self.requires("glfw/3.3.7")
        self.requires("qt/6.7.3")
        self.requires("ffmpeg/6.1")
        self.requires("spdlog/1.10.0")
        self.requires("openal/1.22.2")
        self.requires("opencl-headers/2022.01.04")
        self.requires("opencl-icd-loader/2022.01.04")
        self.requires("libalsa/1.2.10", override=True)
        self.requires("fmt/8.1.1", override=True)
        self.requires("libx264/cci.20240224")
        self.requires("libx265/3.4")
        self.requires("mdl/2024.1.1")

    def configure(self):
        self.options["qt/*"].shared = True
        self.options["qt/*"].gui = True
        self.options["qt/*"].qtshadertools = True
        self.options["qt/*"].qtdeclarative = True
        self.options["qt/*"].qtsvg = True
        self.options["spdlog/*"].shared = True
        if self.settings.os == "Windows":
            self.options["nvcloth/*"].shared = True
    
    def generate(self):
        project_path = os.path.dirname(os.path.abspath(__file__))
        dependencies_need_to_copy = ["spdlog", "nvcloth"]
        for dependency in dependencies_need_to_copy:
            if self.settings.os == "Windows":
                if self.settings.arch == "x86":
                    copy(
                        self, "*.dll", src=self.dependencies[dependency].cpp_info.bindir, dst=os.path.join(project_path, "lib/binaries/win86_Release")
                    )
                    copy(
                        self, "*.dll", src=self.dependencies[dependency].cpp_info.bindir, dst=os.path.join(project_path, "lib/binaries/win86_Debug")
                    )
                elif self.settings.arch == "x86_64":
                    copy(
                        self, "*.dll", src=self.dependencies[dependency].cpp_info.bindir, dst=os.path.join(project_path, "lib/binaries/win64_Release")
                    )
                    copy(
                        self, "*.dll", src=self.dependencies[dependency].cpp_info.bindir, dst=os.path.join(project_path, "lib/binaries/win64_Debug")
                    )
                else:
                    raise Exception("Unsupported architecture: {}".format(self.settings.arch))
            elif self.settings.os == "Linux":
                copy(
                    self, "*.so", src=self.dependencies[dependency].cpp_info.bindir, dst=os.path.join(project_path, "lib/binaries/linux")
                )
            elif self.settings.os == "Macos":
                copy(
                    self, "*.dylib", src=self.dependencies[dependency].cpp_info.bindir, dst=os.path.join(project_path, "lib/binaries/macos")
                )
            else:
                raise Exception("Unsupported OS: {}".format(self.settings.os))

    def imports(self):
        self.copy(
            "*.dll", src="bin", dst="../lib/binaries/win86_Release", excludes="Qt6*.dll"
        )
        self.copy(
            "*.dll", src="bin", dst="../lib/binaries/win86_Debug", excludes="Qt6*.dll"
        )
        self.copy(
            "*.dll", src="bin", dst="../lib/binaries/win64_Release", excludes="Qt6*.dll"
        )
        self.copy(
            "*.dll", src="bin", dst="../lib/binaries/win64_Debug", excludes="Qt6*.dll"
        )

    def layout(self):
        cmake_layout(self)
