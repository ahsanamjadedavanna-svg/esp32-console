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
(paste table from earlier)
