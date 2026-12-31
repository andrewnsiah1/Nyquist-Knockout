When running this project, the ST7735R must be connected. The slidepot is connected to PB18.

Derived from Texas Instrument code

spi_controller_multibyte_fifo_poll_LP_MSPM0G3507_nortos_ticlang
spi_controller_command_data_control_LP_MSPM0G3507_nortos_ticlang
spi_peripheral_register_format_LP_MSPM0G3507_nortos_ticlang
Hardware Required
MSPM0G3507 LaunchPad™ Development Kit (LP-MSPM0G3507)
We have tested 5 versions of the 160by128 pixel ST7735R
Adafruit ST7735R Product ID: 358
HiLetgo ST7735 TFT and SDC
wide.hk ST7735R with ADXL335 accelerometer
wide.hk ST7735R with ADXL345 accelerometer
Tyenaza Tyenazaqhf72mi9s3
Bourns PTA2043-2015CPB103 Mouser 652-PTA20432015CPB10
Pin assignments
Serial: PA22 UART2 Rx (receive serial) connected to other microcontroller's PA8
Serial: PA8 UART1 Tx (transmit serial) connected to other microcontroller's PA22
GND connected to other microcontroller's GND
Analog: PB18 ADC1 Channel 5, analog input
Analog: PB20 ADC0 Channel 6, TExaS scope
Serial: SPI1 SCLK: PB9 is ST7735R LCD clock CLK
Serial: SPI1 CS0: PB6 is ST7735R LCD chip select TFT_CS
Serial: SPI1 PICO: PB8 is ST7735R LCD data MOSI
Output: PB15 is ST7735R LCD !RST
Output: PA13 is ST7735R LCD RS
Output: PB0, PB1, PB2, PB3, PB4 to 5-bit DAC
Analog: PA15 12-bit DAC output
Output: PA0 is red LED1, index 0 in IOMUX PINCM table
Output: PB22 is blue LED2, index 49 in IOMUX PINCM table
Output: PB26 is red LED2, index 56 in IOMUX PINCM table
Output: PB27 is green LED2, index 57 in IOMUX PINCM table
Input: PA18 is S2 positive logic switch, index 39 in IOMUX PINCM table
Input: PB21 is S3 negative logic switch, index 48 in IOMUX PINCM table
LaunchPad Jumpers
Remove J16 J17 J18: Disconnects light sensor from the microcontroller PA22 PA27 PA26
J4: Connects PA0 to red LED
J5: Connects PB22 to blue LED2
J6: Connects PB26 to red LED2
J7: Connects PB27 to green LED2

Simplified BSD License (FreeBSD License) Copyright © 2025, Jonathan Valvano, All rights reserved.

Redistribution and use in source and binary forms, with or without modification, are permitted provided that the following conditions are met:

Redistributions of source code must retain the above copyright notice, this list of conditions and the following disclaimer.
Redistributions in binary form must reproduce the above copyright notice, this list of conditions and the following disclaimer in the documentation and/or other materials provided with the distribution.

THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT OWNER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.

The views and conclusions contained in the software and documentation are those of the authors and should not be interpreted as representing official policies, either expressed or implied, of the FreeBSD Project.

For more information, see http://users.ece.utexas.edu/~valvano/.
