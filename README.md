# Hitman Counter

A small in-game overlay mod for **HITMAN World of Assassination**, built with the community [ZHM Mod SDK](https://github.com/OrfeasZ/ZHMModSDK).

[Русская версия](#русский)

## Features

- Press **F4** to show or hide the overlay; **F5** opens its settings.
- Displays the number of living NPCs. Unconscious NPCs count as alive.
- Shows **YOU HAVE BEEN COMPROMISED** when the game reports that Agent 47 was spotted trespassing, had his disguise broken, or failed a frisk.
- Finding a body alone does not trigger the compromised warning.
- Configure the overlay position, background opacity, font size, normal text color, and toggle key in-game. Settings persist between sessions.

## Install (no development tools needed)

1. Open the [latest release page](https://github.com/serpentaria/The-hitman-counter-mod/releases/latest) and download the archive for your storefront under **Assets**:
   - Steam: **HitmanCounter.zip**
   - Epic Games Store: **HitmanCounter-EGS.zip**
2. Extract the entire ZIP, open PowerShell in the extracted folder, and run:

   ```powershell
   powershell -NoProfile -ExecutionPolicy Bypass -File .\Install-HitmanCounter.ps1
   ```

3. The installer detects the selected storefront's standard game location. If it cannot find the game, select its `Retail` folder (the one containing `HITMAN3.exe`) in the folder picker. Confirm the destination before files are copied.
4. Start the game, enable **HitmanCounter** in the ZHM Mod SDK mod selection, and load a mission. Press **F4** to toggle the overlay or **F5** to open its settings. Drag the overlay by its title bar to place it anywhere; adjust opacity/font/color or click the key button and press any keyboard key to rebind the overlay. The overlay has a fixed, screen-aware width, and long warning text wraps onto multiple lines.

Appearance and hotkey settings are saved beside `HitmanCounter.dll` in `HitmanCounter.ini`; overlay position is saved by ImGui in the game's `imgui.ini`. The package includes the ZHM Mod SDK loader and HitmanCounter, but not the SDK's sample mods. You do not need Visual Studio, CMake, or a separate SDK download. The installer preserves unrelated files and mods; existing files with matching names are updated. If Windows denies access to the game folder, run PowerShell as Administrator and repeat the command.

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

- **F4** показывает или скрывает оверлей, **F5** открывает настройки.
- Показывает количество живых NPC. Оглушённые NPC считаются живыми.
- Выводит **YOU HAVE BEEN COMPROMISED**, если игра сообщает, что 47-го заметили в запретной зоне, сорвали маскировку или он провалил досмотр.
- Одно лишь обнаружение тела не вызывает предупреждение.
- В меню можно настроить положение, прозрачность, размер шрифта, цвет текста и клавишу оверлея. Настройки сохраняются между запусками.

### Установка без средств разработки

1. Откройте страницу [последнего релиза](https://github.com/serpentaria/The-hitman-counter-mod/releases/latest) и скачайте архив для своего магазина из раздела **Assets**:
   - Steam: **HitmanCounter.zip**
   - Epic Games Store: **HitmanCounter-EGS.zip**
2. Распакуйте ZIP целиком, откройте PowerShell в распакованной папке и выполните:

   ```powershell
   powershell -NoProfile -ExecutionPolicy Bypass -File .\Install-HitmanCounter.ps1
   ```

3. Установщик автоматически ищет стандартную папку выбранного магазина. Если игру найти не удастся — выберите папку `Retail` (в ней находится `HITMAN3.exe`) в появившемся окне. Перед копированием подтвердите расположение.
4. Запустите игру, включите **HitmanCounter** в окне выбора модов ZHM Mod SDK и загрузите миссию. Нажмите **F4**, чтобы показать оверлей, или **F5**, чтобы открыть настройки. Перетаскивайте окно за заголовок в любое место; в меню можно менять прозрачность и размер шрифта, выбирать цвет на палитре и переназначать клавишу оверлея (нажмите кнопку клавиши и затем нужную клавишу). Ширина окна адаптируется к экрану, а длинное предупреждение переносится на несколько строк.

Внешний вид и клавиша сохраняются в `HitmanCounter.ini` рядом с `HitmanCounter.dll`, а позиция окна — в `imgui.ini` в папке игры. В архив входят загрузчик ZHM Mod SDK и HitmanCounter, но не комплектные примеры модов SDK. Устанавливать Visual Studio, CMake или отдельно скачивать SDK не требуется. Установщик сохраняет остальные файлы и моды; одноимённые файлы SDK будут обновлены. Если Windows запретит запись в папку игры, запустите PowerShell от имени администратора и повторите команду.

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
