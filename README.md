# Hitman Counter

A small in-game overlay mod for **HITMAN World of Assassination**, built with the community [ZHM Mod SDK](https://github.com/OrfeasZ/ZHMModSDK).

[Русская версия](#русский)

## Features

- Press **F4** to show or hide a compact overlay in the upper-right corner.
- Displays the number of living NPCs. Unconscious NPCs count as alive.
- Shows **YOU HAVE BEEN COMPROMISED** when the game reports that Agent 47 was spotted trespassing, had his disguise broken, or failed a frisk.
- Finding a body alone does not trigger the compromised warning.
- The overlay background opacity is set to `0.96`.

## Install (no development tools needed)

1. Open the [v1.0.1 release page](https://github.com/serpentaria/The-hitman-counter-mod/releases/tag/v1.0.1) and download **HitmanCounter.zip** under **Assets**. This is the tested release; do not download the repository's **Source code** archives.
2. Extract the entire ZIP, open PowerShell in the extracted folder, and run:

   ```powershell
   powershell -NoProfile -ExecutionPolicy Bypass -File .\Install-HitmanCounter.ps1
   ```

3. The installer will find the standard Steam installation automatically. If it cannot, select the game's `Retail` folder (the one containing `HITMAN3.exe`) in the folder picker. Confirm the destination before files are copied.
4. Start the game, enable **HitmanCounter** in the ZHM Mod SDK mod selection, load a mission, and press **F4**.

The package includes the ZHM Mod SDK loader and its bundled mods, so you do not need Visual Studio, CMake, or a separate SDK download. The installer preserves unrelated files and mods; existing files with matching names are updated. If Windows denies access to the game folder, run PowerShell as Administrator and repeat the command.

## Build from source

Building is only needed if you want to modify the mod. This project builds against the community [ZHM Mod SDK](https://github.com/OrfeasZ/ZHMModSDK) and requires Visual Studio with the **Desktop development with C++** workload and the SDK's dependencies.

1. Clone the ZHM Mod SDK repository with its submodules.
2. Copy `CMakeLists.txt`, `The hitman counter mod.cpp`, and `The hitman counter mod.h` from this repository into `Mods/HitmanCounter` in the SDK checkout.
3. Add `HitmanCounter` once to the `MODS` list in the SDK's root `CMakeLists.txt`.
4. From the SDK root, configure and build the mod:

   ```powershell
   cmake --preset x64-Release
   cmake --build _build/x64-Release --target HitmanCounter
   ```

5. Copy `_build/x64-Release/Mods/HitmanCounter/HitmanCounter.dll` into `<HITMAN 3 installation directory>/Retail/mods`.

## Русский

Небольшой внутриигровой оверлей для **HITMAN World of Assassination**, созданный на базе общественного [ZHM Mod SDK](https://github.com/OrfeasZ/ZHMModSDK).

### Возможности

- **F4** показывает или скрывает компактное окно в правом верхнем углу.
- Показывает количество живых NPC. Оглушённые NPC считаются живыми.
- Выводит **YOU HAVE BEEN COMPROMISED**, если игра сообщает, что 47-го заметили в запретной зоне, сорвали маскировку или он провалил досмотр.
- Одно лишь обнаружение тела не вызывает предупреждение.
- Непрозрачность фона окна — `0.96`.

### Установка без средств разработки

1. Откройте страницу релиза [v1.0.1](https://github.com/serpentaria/The-hitman-counter-mod/releases/tag/v1.0.1) и скачайте **HitmanCounter.zip** в разделе **Assets**. Это проверенный релиз; не скачивайте архивы **Source code**.
2. Распакуйте ZIP целиком, откройте PowerShell в распакованной папке и выполните:

   ```powershell
   powershell -NoProfile -ExecutionPolicy Bypass -File .\Install-HitmanCounter.ps1
   ```

3. Установщик автоматически найдёт стандартную установку Steam. Если не найдёт — выберите папку `Retail` игры (в ней находится `HITMAN3.exe`) в появившемся окне. Перед копированием подтвердите выбранное расположение.
4. Запустите игру, включите **HitmanCounter** в окне выбора модов ZHM Mod SDK, загрузите миссию и нажмите **F4**.

В архив уже входят загрузчик ZHM Mod SDK и его комплектные моды, поэтому устанавливать Visual Studio, CMake или отдельно скачивать SDK не требуется. Установщик сохраняет остальные файлы и моды; одноимённые файлы SDK будут обновлены. Если Windows запретит запись в папку игры, запустите PowerShell от имени администратора и повторите команду.

### Сборка из исходников

Собирать мод нужно только при желании изменить его. Для сборки требуются Visual Studio с workload **Разработка классических приложений на C++**, зависимости SDK и [ZHM Mod SDK](https://github.com/OrfeasZ/ZHMModSDK).

1. Склонируйте репозиторий ZHM Mod SDK вместе с его submodules.
2. Скопируйте `CMakeLists.txt`, `The hitman counter mod.cpp` и `The hitman counter mod.h` из этого репозитория в `Mods/HitmanCounter` внутри папки SDK.
3. Один раз добавьте `HitmanCounter` в список `MODS` в корневом `CMakeLists.txt` SDK.
4. Из корневой папки SDK настройте и соберите мод:

   ```powershell
   cmake --preset x64-Release
   cmake --build _build/x64-Release --target HitmanCounter
   ```

5. Скопируйте `_build/x64-Release/Mods/HitmanCounter/HitmanCounter.dll` в `<папка HITMAN 3>/Retail/mods`.

Бинарные файлы и компоненты ZHM Mod SDK в проект не входят в исходный репозиторий; они включаются в готовый архив релиза для удобства установки.
