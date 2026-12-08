# Tuxtris

Tuxtris is a Block Stacking game that is Very configurable via a Lua file.

Its Written with minimal Dependencies using C++ and OpenGL for Rendering GLFW for window Creation and input handling, miniaudio for playing sounds and stb_image for reading images.

# Building and running

```bash
git clone https://github.com/Echsm/Tuxtris.git
cd Tuxtris
make
./Tuxtris
```

# Controls

## Keyboard

| Key   | Action      |
| ----- | ----------- |
| Up    | Rotate Left |
| Right | Move Right  |
| Left  | Move Left   |
| Down  | Soft Drop   |
| Space | Hard Drop   |
| CTRL  | Sonic Drop  |
| Shift | Pocket      | 
| P     | Pause Game  |
| ESC   | Quit Game   |


## Gamepad

| Button | Action       |
| ------ | ------------ |
| Y/A    | Rotate Left  |
| X/B    | Rotate Right |
| Right  | Move Right   |
| Left   | Move Left    |
| Down   | Soft Drop    |
| Up     | Hard Drop    |
| -      | Sonic Drop   |
| +      | Pause        |
| RB/LB  | Pocket       |


# Configuration

The Configuration is pretty easy there are two configuration files: `settings.lua`  controls most configuration while `block.glsl` defines how the blocks are rendered. 
