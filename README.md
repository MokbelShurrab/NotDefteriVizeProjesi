# NotDefteri

öğrenci not programı.

Ad-soyad: MOKBEL H M SHURRAB

Öğrenci Numarası: 449915

## derleme

mac / linux:

```
cmake -S . -B build
cmake --build build
./build/uygulama
ctest --test-dir build --output-on-failure
```

Programı aç. 7 ye bas. Sonra 5 deyip 202612345 yaz. Ayşe nin karnesi gelir.


windows:

```
cmake -S . -B build
cmake --build build
.\build\Debug\uygulama.exe
ctest --test-dir build -C Debug --output-on-failure
```
Remove-Item -Recurse -Force .\build -ErrorAction SilentlyContinue
& "C:\Program Files\CMake\bin\cmake.exe" -S . -B build
& "C:\Program Files\CMake\bin\cmake.exe" --build build --config Debug
.\build\Debug\uygulama.exe

CMake'in ve Visual Studio'nun "Desktop development with C++" iş yükünün kurulu olduğundan emin olun.