# Nyquist Knockout

A 2D fighting game for the TI MSPM0G3507 LaunchPad, written in C for ECE319K Lab 9. You move around an ST7735R color LCD with two slide potentiometers and punch your way through three opponents: Chin, Yerraballi and Valvano.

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

| File | Purpose |
|---|---|
| `Lab9Main.c` | Game loop, movement, combat and screens |
| `Switch.c`, `LED.c` | Button and LED drivers |
| `Sound.c` | Sound playback |
| `SmallFont.c` | Small number font |
| `images.h` | Sprite bitmaps |
| `sounds/` | Audio files, converted arrays and the conversion script |

## Building

Some files needed to build are not in this repository:

- The course `inc` folder, placed next to this project: `ADC1`, `Arabic`, `Clock`, `DAC5`, `LaunchPad`, `SPI`, `ST7735`, `TExaS` and `Timer` (`.c` and `.h` files). `ADC1.c` must define `ADCinit`, `ADCin`, `ADC0init` and `ADC0in`.
- `ticlang/startup_mspm0g3507_ticlang.c`
- The Code Composer Studio project files (`.project`, `.cproject`, `.ccsproject`)

You also need the TI MSPM0 SDK. Then:

1. Create an `images` folder and move `images.h` into it, since `Lab9Main.c` includes `images/images.h`.
2. Import or recreate the project in Code Composer Studio.
3. Build and flash it to the LaunchPad.

## Known issues

- The LEDs share PB1 and PB2 with the DAC, which may distort sound.
- After a loss, the grunt sound restarts continuously until the board is reset.

## Credits

Built on the ECE319K Lab 9 starter project by Jonathan Valvano, with a sound conversion script by Ramesh Yerraballi. See `README.html` for the starter project's license.
