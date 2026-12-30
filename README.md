# Nyquist Knockout

A 2D fighting game for the TI MSPM0G3507 LaunchPad, written in C for ECE319K Lab 9. You move around an ST7735R color LCD with two slide potentiometers and punch your way through three opponents: Chin, Yerraballi and Valvano.

## Setup

You need two files:

- `Nyquist_Knockout.zip`, the game project (unzips to `ECE319K_Lab9/`)
- `inc.zip`, the course drivers (unzips to `inc/`)

You also need [Code Composer Studio](https://www.ti.com/tool/CCSTUDIO) and the TI MSPM0 SDK. The project was last built with SDK 2.09 and the TI Arm Clang 4.0 compiler.

1. Unzip both files into the same folder. The two folders must sit side by side and keep these names:

```
NyquistKnockout/
├── ECE319K_Lab9/
└── inc/
```

2. In Code Composer Studio, import `ECE319K_Lab9` as an existing CCS project.
3. Run **Clean**, then **Build**.
4. Wire the hardware as shown below.
5. Connect the LaunchPad by USB and start **Debug** to flash it, then run the program.

## How to play

1. On the start screen, choose a language: right button for English, left button for Spanish. This sets the win and lose messages.
2. Move with the two slide pots (one for horizontal, one for vertical).
3. Overlap the current opponent and press the right button to punch.
4. After 10 punches, the left button performs a stronger special kick.

You fight the opponents in order. Beat all three to win. You lose if your health reaches zero. Reset the board to play again.

| Fighter | Health | Damage per hit |
|---|---|---|
| You | 100 | 2 (special: 20) |
| Chin | 50 | 2 |
| Yerraballi | 60 | 3 |
| Valvano | 70 | 4 |

## Hardware

| Part | Pins |
|---|---|
| LP-MSPM0G3507 LaunchPad | |
| ST7735R 128x160 LCD (SPI) | PB9 (SCK), PB8 (MOSI), PB6 (CS), PB15 (reset), PA13 (RS) |
| Slide pots | PB18 (horizontal), PB20 (vertical) |
| Buttons | PB16 (right), PB17 (left) |
| LEDs | PB1, PB2 |
| 5-bit DAC and speaker | PB0–PB4 |

## How it works

- A 30 Hz timer interrupt reads the slide pots (averaging 8 samples) and buttons, and advances the animations.
- The main loop moves the fighters, checks for overlap and hits, and draws the screen.
- Sound effects play through the DAC from a SysTick interrupt at about 11 kHz.

## Project layout

| Path (in `ECE319K_Lab9/`) | Purpose |
|---|---|
| `Lab9Main.c` | Game loop, movement, combat and screens |
| `Switch.c`, `LED.c` | Button and LED drivers |
| `Sound.c` | Sound playback |
| `SmallFont.c` | Small number font |
| `images/` | Sprite bitmaps (`images.h`) and source art |
| `sounds/` | Audio files, converted arrays and the conversion script |
| `ticlang/` | Startup code |
| `targetConfigs/` | Debug probe settings |

The `inc/` folder supplies the LCD, SPI, ADC, DAC, clock and timer drivers.

## Troubleshooting

- **Missing files in `inc/`:** check that `inc` is beside `ECE319K_Lab9`, not inside it or in a second nested `inc` folder.
- **SDK not found:** install the MSPM0 SDK and select it in the project properties.
- **Undefined `Sound_Shoot`:** add `void Sound_Shoot(void){}` to `Sound.c`.

## Known issues

- Sound may be distorted. `DAC5.c` does not configure or clear PB1 and PB2 as DAC pins (the LEDs use them), and its mask includes PB18, the horizontal slide pot pin.
- After a loss, the grunt sound restarts continuously until the board is reset.

## Credits

Built on the ECE319K Lab 9 starter project by Jonathan Valvano, with a sound conversion script by Ramesh Yerraballi. See `README.html` for the starter project's license.
