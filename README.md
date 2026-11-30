# Friend Popup (Geode 6.1.0 / GD 2.2091)

Hold Up or Right arrow and your friend covers the screen.

To swap the picture, replace `resources/friend.png` (keep the file name).

## Build with GitHub (easiest, no compilers needed)
1. Make a new GitHub repo and upload this whole folder, including `.github/`.
2. Go to the **Actions** tab. The "Build Geode Mod" workflow runs automatically.
3. When it finishes, download **Build Output** and unzip it to get the `.geode` file.
4. Drop the `.geode` file into your Geode mods folder
   (in-game: Geode → settings/gear → *Open Mods Folder*), then restart GD.

## Build locally (Windows)
Needs Visual Studio 2022 (C++ workload), CMake, and the Geode CLI.
```
geode sdk install
geode sdk update v6.1.0
geode sdk install-binaries
geode build
```
The `.geode` file ends up in `build/`.
