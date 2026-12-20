# Arduino UNO Jingle Bell

My first Arduino project! 

I am a student and still learning Arduino, electronics, GitHub, and coding. This project plays a Jingle Bells melody using a buzzer while pairs of colourful LEDs chase along with the music.

The code and wiring may not be perfect, but I built this project to learn and have fun. If you find a bug, have an improvement idea, or want to make the melody/lights better, I would really appreciate your help.

## Preview in Wokwi

You can preview and run the project online in Wokwi:

[Open the Wokwi simulation](https://wokwi.com/projects/483934767262623745)

Click the slide switch in Wokwi to start or stop the music.

## Features

- Plays the Jingle Bells melody
- Starts with the “Dashing through the snow” verse
- Repeats the Jingle Bells chorus
- Uses separated beeps instead of one continuous tone
- Four pairs of LEDs chase with the music
- Rocker switch immediately starts or stops the project
- Runs from USB while programming or a 9V battery after uploading

## Materials Used

- Arduino Uno clone with CH340 USB chip
- USB-A to USB-B cable
- Mini breadboard
- 2 red LEDs
- 2 yellow LEDs
- 2 light-green LEDs
- 2 blue LEDs
- 8 × 330 ohm resistors  
  - One resistor is needed for every LED
- Small rocker switch
- Passive buzzer
- Male-to-male jumper wires
- 9V battery with snap clip and 2.1mm barrel plug

## Pin Connections

| Arduino Pin | Connected Part |
|---|---|
| D2 | 2 red LEDs |
| D3 | 2 yellow LEDs |
| D4 | 2 light-green LEDs |
| D5 | 2 blue LEDs |
| D6 | Rocker switch to GND |
| D8 | Passive buzzer |
| GND | Shared breadboard negative rail |

Each LED has its own 330 ohm resistor connected to GND.

## How It Works

1. Connect the Arduino to your computer with USB.
2. Open `sketch.ino` in the Arduino IDE.
3. Select **Arduino Uno** and the correct COM port.
4. Upload the sketch.
5. Turn the rocker switch on to start the song.
6. Turn the switch off to stop the music and LEDs immediately.
7. After testing, unplug USB and use the 9V battery through the Arduino barrel jack.

> > This is a beginner project, so please check and test the Wokwi simulation before building or running it with real hardware.

## Files

- `sketch.ino` — Arduino code for the music, switch, buzzer, and LED chase
- `diagram.json` — Wokwi circuit diagram

## Improvements Welcome

This is a beginner project, so feedback is welcome!

Possible improvements:

- Better melody timing
- More Christmas songs
- Different LED patterns
- A button to choose songs
- A proper enclosure or decoration
- Support for an active buzzer

Thanks for checking out my first Arduino project! 