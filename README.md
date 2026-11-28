# ЛР6 — варіант 1
C++20, CMake, без зовнішніх бібліотек.
У x64 Native Tools Command Prompt:
```cmd
cd /d C:\LR6
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Debug
cmake --build build
```
```
for /L %i in (1,1,10) do @build\RaceUnsafe.exe
for /L %i in (1,1,5) do @build\RaceMutex.exe
for /L %i in (1,1,5) do @build\RaceAtomic.exe
build\DeadlockUnsafe.exe
```
Остання програма навмисно зависає: зробити скріншот та натиснути Ctrl+C.
```
build\DeadlockScoped.exe
build\DeadlockOrdered.exe
build\LogProcessor.exe 2 120
notepad events.log
build\LogProcessor.exe 1 120
build\LogProcessor.exe 4 120
build\LogProcessor.exe 2 400
build\LogProcessor.exe 2 120 off
cmake -S . -B build-release -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build-release --target AsyncSum
build-release\AsyncSum.exe
```
Файл events.log перезаписується кожним запуском. Час і порядок повідомлень залежать від комп'ютера. RaceUnsafe має навмисну невизначену поведінку. Для порівняння часу використовуйте власні результати. Якщо vcpkg активовано глобально, цей проєкт не потребує його.
