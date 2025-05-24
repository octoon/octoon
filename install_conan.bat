
:: Install conan dependencies

if exist repo (
  cd repo
) else (
  mkdir repo && cd repo
)

if exist recipes (
  cd recipes
) else (
  mkdir recipes && cd recipes
)

git clone https://github.com/octoon/conan-clang.git
git clone https://github.com/octoon/conan-mdl.git

cd ../../

:: if octoonlocalrepo not in conan remotes, add it
conan remote list | findstr octoonlocalrepo >nul
if %errorlevel% == 0 (
  echo octoonlocalrepo already in conan remotes
) else (
  conan remote add octoonlocalrepo ./repo --allowed-packages="mdl/*" --allowed-packages="clang/*"
)

conan install --requires=mdl/2024.1.1 -r=octoonlocalrepo --build=missing