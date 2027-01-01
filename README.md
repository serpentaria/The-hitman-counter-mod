# Hitman Counter

A small in-game overlay mod for **HITMAN World of Assassination**, built with the community [ZHM Mod SDK](https://github.com/OrfeasZ/ZHMModSDK).

[Русская версия](#русский)

## Features

- Press **F4** to show or hide a compact overlay in the upper-right corner.
- Displays the number of living NPCs. Unconscious NPCs count as alive.
- Shows **YOU HAVE BEEN COMPROMISED** when the game reports that Agent 47 was spotted trespassing, had his disguise broken, or failed a frisk.
- Finding a body alone does not trigger the compromised warning.
- The overlay background opacity is set to `0.96`.

## Requirements

- HITMAN World of Assassination for Windows.
- The ZHM Mod SDK loader installed in the game's `Retail` directory.
- Visual Studio with the **Desktop development with C++** workload and the dependencies required by the ZHM Mod SDK.

## Build and install

This repository contains the mod source, not a standalone loader. To build it:

1. Install the [ZHM Mod SDK loader](https://github.com/OrfeasZ/ZHMModSDK#usage-mod-loader--mods) by following its instructions.
2. Clone the [ZHM Mod SDK repository](https://github.com/OrfeasZ/ZHMModSDK) with its submodules.
3. Copy `CMakeLists.txt`, `The hitman counter mod.cpp`, and `The hitman counter mod.h` from this repository into `Mods/HitmanCounter` in the SDK checkout.
4. Add `HitmanCounter` once to the `MODS` list in the SDK's root `CMakeLists.txt`.
5. From the SDK root, configure the Release preset and build this mod. Replace the placeholder with the root directory of your game installation (not its `Retail` subdirectory):

   ```powershell
   cmake --preset x64-Release -DGAME_INSTALL_PATH="<HITMAN 3 installation directory>"
   cmake --build --preset x64-Release --target HitmanCounter
   ```

6. Copy the resulting `HitmanCounter.dll` from `_build/x64-Release/Mods/HitmanCounter` into `<HITMAN 3 installation directory>/Retail/mods`. Keep the SDK loader installed; the mod DLL alone is not sufficient.
7. Launch the game, enable **HitmanCounter** in the SDK mod-selection dialog, load a mission, and press **F4**.

The SDK build may require additional setup. See the [ZHM Mod SDK documentation](https://github.com/OrfeasZ/ZHMModSDK) for its current prerequisites and build notes. This project does not include SDK binaries.

## Русский

Небольшой внутриигровой оверлей для **HITMAN World of Assassination**, созданный на базе общественного [ZHM Mod SDK](https://github.com/OrfeasZ/ZHMModSDK).

### Возможности

- **F4** показывает или скрывает компактное окно в правом верхнем углу.
- Показывает количество живых NPC. Оглушённые NPC считаются живыми.
- Выводит **YOU HAVE BEEN COMPROMISED**, если игра сообщает, что 47-го заметили в запретной зоне, сорвали маскировку или он провалил досмотр.
- Одно лишь обнаружение тела не вызывает предупреждение.
- Непрозрачность фона окна — `0.96`.

### Требования

- HITMAN World of Assassination для Windows.
- Установленный загрузчик ZHM Mod SDK в папку `Retail` игры.
- Visual Studio с workload **Разработка классических приложений на C++** и зависимости, необходимые ZHM Mod SDK.

### Сборка и установка

В репозитории находятся исходники мода, а не самостоятельный загрузчик.

1. Установите [загрузчик ZHM Mod SDK](https://github.com/OrfeasZ/ZHMModSDK#usage-mod-loader--mods) по официальной инструкции.
2. Склонируйте [репозиторий ZHM Mod SDK](https://github.com/OrfeasZ/ZHMModSDK) вместе с его submodules.
3. Скопируйте `CMakeLists.txt`, `The hitman counter mod.cpp` и `The hitman counter mod.h` из этого репозитория в `Mods/HitmanCounter` внутри папки SDK.
4. Один раз добавьте `HitmanCounter` в список `MODS` в корневом `CMakeLists.txt` SDK.
5. В PowerShell из корневой папки SDK настройте Release и соберите мод. Вместо примера укажите корневую папку игры, а не её подпапку `Retail`:

   ```powershell
   cmake --preset x64-Release -DGAME_INSTALL_PATH="<путь к папке HITMAN 3>"
   cmake --build --preset x64-Release --target HitmanCounter
   ```

6. Скопируйте полученный `HitmanCounter.dll` из `_build/x64-Release/Mods/HitmanCounter` в `<папка HITMAN 3>/Retail/mods`. Загрузчик SDK должен оставаться установленным — одной DLL мода недостаточно.
7. Запустите игру, включите **HitmanCounter** в окне выбора модов SDK, загрузите миссию и нажмите **F4**.

Для дополнительных требований и примечаний по сборке смотрите актуальную [документацию ZHM Mod SDK](https://github.com/OrfeasZ/ZHMModSDK). Бинарные файлы SDK в этот репозиторий не входят.
