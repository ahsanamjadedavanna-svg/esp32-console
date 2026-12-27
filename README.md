# esp32-console
a small esp32 based gaming console running basic games like doom. cheap and simple to set up 
___________________________________________________________________________________________________________________________________
# (Project name)
(One line: what it is)

![Console](images/cad_angle.png)

## Why I made it
It is a cool side project . Fun to set up and use . good for beginners to learn basic stuff and soldering 

## Features
**Working in simulator**
- menu showing Doom,game,video and  audio
- working block game
- other feautures are not tested

**Planned**
- Running doom and doom 2 
- playing some videos
-playing audio files 

## Pictures
![Front](images/cad_front.png)
![Inside](images/cad_inside.png)
![Menu](images/sim_menu.png)
![Game](images/sim_game.png)

## Hardware and wiring
| Part | Job |
|---|---|
| ESP32-S3 N16R8 | Runs everything |
| 2.8" 320×240 SPI screen | Display |
| Screen's SD slot | Music and video storage (planned) |
| 8 push buttons | Controls |
| MAX98357A amp and speaker | Sound (planned) |
| 2 perfboards and header pins | Hold buttons and board |
![Wiring](docs/wiring.png)

## How to run in Wokwi
1.Open a new ESP32-S3 Arduino project [ https://wokwi.com/projects/new/esp32-s3 ]
2.In sketch.ino, delete everything and paste my code.
3.In diagram.json, replace everything with my file.
4.In Library Manager, click + and add Adafruit GFX Library and Adafruit ILI9341.
5.Press the green ▶ button. The first build can take a minute or so, and you should then see the main menu.

## CAD
all files including onshape link is in cad/

## Credits
Claude (AI): game and menu code, CAD model(checking if parts will fit ) planning help
Adafruit: Adafruit_GFX and Adafruit_ILI9341 libraries (plus others in your libraries.txt)
cocus: esp32-ili9341-doom-lvgl, planned Doom base
Wokwi: simulator
## Bill of materials
| Part | Qty | Unit ₹ | Total ₹ | Link |
|---|---|---|---|---|
| ESP32-S3 N16R8 dev board | 1 | 849 | 849 | [Robu](https://robu.in/product/esp32-s3-devkit-esp32-s3-wroom-1-n16r8/) |
| 2.8" SPI TFT display | 1 | 629 | 629 | [Robu](https://robu.in/product/2-8-inch-spi-screen-module-tft-interface-240-x-320-without-touch/) |
| Tactile push buttons (pack of 10) | 10 | 6.9 | 69 | [Robu](https://robu.in/product/12x12x7-3mm-tactile-push-button-switch-10pcs/) |
| Perfboard 7x9 cm, single sided | 2 | 42 | 84 | [Robu](https://robu.in/product/7-x-9-cm-universal-pcb-prototype-board-single-sided-2-54mm-hole-pitch/) |
| Male to female jumper wires | 1 | 48 | 48 | [Robu](https://robu.in/product/male-to-female-jumper-wires-40pcs-20cm/) |
| Male and female header pins | 1 | 32 | 32 | [Link](https://welinkly.com/fjvqnq8k) |
| Round button caps (pack of 10) | 10 | 2.9 | 29 | [Robu](https://robu.in/product/round-cap-for-momentary-tactile-push-button-switch-12x12x7-3mm-yellow-pack-of-10/) |
| Project box / case | 1 | 250 | 250 | Local or 3D printed |
| USB cable | 1 | 0 | 0 | Already owned |
| Speaker and amp board | 1 | 0 | 0 | Already owned |
| Power bank | 1 | 0 | 0 | Already owned |
| Shipping | 1 | 100 | 100 | Estimate |
| **Total** | | | **2090** | |
