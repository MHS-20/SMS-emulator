# SMSemu — Sega Master System Emulator

A Sega Master System emulator written in C++17 for Linux/Unix, supporting SDL2
hardware-accelerated rendering.

## Quick Start

```bash
# Install dependencies (Arch)
sudo pacman -S sdl2 cmake gcc

# Build
mkdir build && cd build
cmake .. -DCMAKE_CXX_STANDARD=17
make

# Run
cd ..
./build/smsemu
```

Place Sega Master System ROMs (`.sms` files) in the `ROMS/` folder, then edit
`settings.ini` to point to the desired ROM:

```ini
ROMName:ROMS/My Game (USA, Europe).sms*
TargetFPS:60*
```

- `TargetFPS` set to `60` (NTSC) or `50` (PAL). Use `-1` for unthrottled.

## Controls

| Key | Action |
|-----|--------|
| Arrow keys | D-Pad |
| A | Fire A (jump / primary action) |
| S | Fire B (secondary action) |
| Backspace | Reset (NMI) |

Player 2 (numpad): 4/6 left/right, 7/9 fire A/B, 8/2 up/down.

## Architecture

### Emulation Pipeline

Each frame:

1. `MasterSystem::game_loop()` synchronizes to the target FPS.
2. `Emulator::update()` is called once per frame:
   - `TMS9918A::reset_screen()` clears the pixel buffer.
   - The main loop interleaves CPU instruction execution, VDP cycle updates,
     and PSG audio generation:

     ```
     while (!vdp has finished a frame) {
         execute one Z80 opcode  →  returns CPU cycles
         advance VDP by cycles    →  renders scanlines to pixel buffer
         advance PSG by cycles    →  generates audio samples
     }
     ```

   - The loop exits when the VDP signals a completed frame
     (vertical counter wraps after scanline 255).
3. `MasterSystem::render()` uploads the VDP pixel buffer to an SDL2 texture
   and presents it.

### Z80 CPU

Full Z80 instruction set including undocumented opcodes. The CPU state lives
in `Z80Context` — a flat struct containing all registers, 1MB of cartridge ROM,
64KB of internal RAM, and function pointers for the memory and I/O buses.

Instruction execution follows the standard Z80 decode cycle:

```
execute_next_opcode():
    fetch opcode byte at PC
    call execute_opcode(opcode)
        increment R register
        dispatch via switch table
```

Prefixed opcodes (CB, ED, DD, FD, DDFDCB) are handled in `z80_ddfd.hpp`.
The DD/FD default case falls through to the standard opcode handler for
opcodes unaffected by the IX/IY prefix.

### VDP (TMS9918A)

Implements both Mode 2 (legacy TMS9918) and Mode 4 (standard SMS) rendering.
The VDP processes cycles synchronously with the CPU:

- **684 machine cycles per scanline**
- Active display: scanlines 0–191 (configurable to 224 or 240)
- VBlank: scanlines 192–255 (NTSC) or 192–312 (PAL)
- Frame complete when vertical counter wraps from 255 → 0

Rendering writes directly to a 256×192 (or 224/240) RGB pixel buffer
(`screen_standard`, `screen_med`, `screen_high`). The host renderer
uploads this buffer to the GPU each frame.

### Memory Mapper

The SMS uses bank switching to address up to 1MB of cartridge ROM:

| Address Range | Maps To |
|---------------|---------|
| 0x0000–0x03FF | Fixed ROM (first 1KB) |
| 0x0400–0x3FFF | Bank 0 (16KB slot, pageable) |
| 0x4000–0x7FFF | Bank 1 (16KB slot, pageable) |
| 0x8000–0xBFFF | Bank 2 (16KB slot, pageable or RAM) |
| 0xC000–0xDFFF | Internal RAM (8KB, mirrored at 0xE000) |
| 0xFFFC–0xFFFF | Memory control registers |

Writing to 0xFFFC–0xFFFF enables ROM paging or RAM banking. Also supports
the CodeMasters mapper (writes to 0x0000, 0x4000, 0x8000).

### PSG (SN79489)

4-channel programmable sound generator (3 tone + 1 noise). Audio is generated
synchronously with CPU cycles and streamed through SDL2's audio callback
(44100 Hz, 16-bit signed mono).

## Build System

CMake 3.10+ with C++17. Dependencies:

- **SDL2** — windowing, input, audio, and hardware-accelerated rendering
- **GCC** or Clang with C++17 support

The rendering backend uses SDL2's texture streaming
(`SDL_UpdateTexture` + `SDL_RenderCopy`) — no OpenGL required.

## Known Limitations

- **Sonic the Hedgehog** boots but gets stuck during initialization (VDP
  register writes in a tight loop with display disabled).
- **Psycho Fox** may not respond to input on the title screen (some games
  require more accurate controller port TH/TR multiplexing).
- **Sega Mark III / SG-1000** compatibility is not implemented (Mode 2
  rendering exists but is untested).
- **Save states** are not supported.
- **PAL timing** is not fully tested.
- Some games may exhibit minor graphical glitches due to VDP timing
  inaccuracies in cycle-accurate scanline rendering.

## Configuration

`settings.ini` uses a simple `Key:Value*` format where `*` marks a trailing
comment:

```ini
* Comment line (must start with *)
ROMName:ROMS/game.sms*  ROM file path relative to working directory
TargetFPS:60*           Frames per second (-1 = unthrottled)
```

The file is loaded from the current working directory.
