#include <ResponsiveAnalogRead.h>
#include <StevesAwesomeButton.h>
#include <Adafruit_NeoPixel.h>

// declaring on/off switch
const int powerSwitch = 15;

// declaring faders
ResponsiveAnalogRead channel_1(A9, true);
ResponsiveAnalogRead channel_2(A8, true);
ResponsiveAnalogRead channel_3(A7, true);
ResponsiveAnalogRead channel_4(A6, true);
ResponsiveAnalogRead channel_5(A5, true);
ResponsiveAnalogRead channel_6(A4, true);
ResponsiveAnalogRead channel_7(A3, true);
ResponsiveAnalogRead channel_8(A2, true);
ResponsiveAnalogRead master(A0, true);

// declaring neopixels
// 18 total neopixels wired in series to Digital Pin 33 on Teensy
const int NUM_LEDS = 18;
const int RECORD_LED = 17; 
const int POWER_LED = 16;
Adafruit_NeoPixel neopixel = Adafruit_NeoPixel(NUM_LEDS, 33, NEO_RGB);

// declaring faders & corresponding counters
int channel_1_val, channel_1_mapped, last_channel_1_mapped = -1;
int channel_2_val, channel_2_mapped, last_channel_2_mapped = -1;
int channel_3_val, channel_3_mapped, last_channel_3_mapped = -1;
int channel_4_val, channel_4_mapped, last_channel_4_mapped = -1;
int channel_5_val, channel_5_mapped, last_channel_5_mapped = -1;
int channel_6_val, channel_6_mapped, last_channel_6_mapped = -1;
int channel_7_val, channel_7_mapped, last_channel_7_mapped = -1;
int channel_8_val, channel_8_mapped, last_channel_8_mapped = -1;
int master_val, master_mapped, last_master_mapped = -1;

// declaring mute buttons
StevesAwesomeButton channel_1_mute(32, 0, INPUT_PULLUP);
StevesAwesomeButton channel_2_mute(31, 1, INPUT_PULLUP);
StevesAwesomeButton channel_3_mute(30, 2, INPUT_PULLUP);
StevesAwesomeButton channel_4_mute(29, 3, INPUT_PULLUP);
StevesAwesomeButton channel_5_mute(28, 4, INPUT_PULLUP);
StevesAwesomeButton channel_6_mute(27, 5, INPUT_PULLUP);
StevesAwesomeButton channel_7_mute(26, 6, INPUT_PULLUP);
StevesAwesomeButton channel_8_mute(25, 7, INPUT_PULLUP);

// declaring solo buttons
StevesAwesomeButton channel_1_solo(24, 8, INPUT_PULLUP);
StevesAwesomeButton channel_2_solo(12, 9, INPUT_PULLUP);
StevesAwesomeButton channel_3_solo(11, 10, INPUT_PULLUP);
StevesAwesomeButton channel_4_solo(10, 11, INPUT_PULLUP);
StevesAwesomeButton channel_5_solo(9, 12, INPUT_PULLUP);
StevesAwesomeButton channel_6_solo(8, 13, INPUT_PULLUP);
StevesAwesomeButton channel_7_solo(7, 14, INPUT_PULLUP);
StevesAwesomeButton channel_8_solo(6, 15, INPUT_PULLUP);

// declaring record button
StevesAwesomeButton recordButton(34, 16, INPUT_PULLUP);

// creating button array
const int NUM_BUTTONS = 17;
StevesAwesomeButton* buttons[NUM_BUTTONS] = { 
  &channel_1_mute, &channel_2_mute, &channel_3_mute, &channel_4_mute, 
  &channel_5_mute, &channel_6_mute, &channel_7_mute, &channel_8_mute, 
  &channel_1_solo, &channel_2_solo, &channel_3_solo, &channel_4_solo, 
  &channel_5_solo, &channel_6_solo, &channel_7_solo, &channel_8_solo, &recordButton
};

// initiating a variable that holds whether LED is on or off
bool ledState[NUM_BUTTONS] = {false};

void setup() {

  pinMode(powerSwitch, INPUT_PULLUP);

  neopixel.begin();
  neopixel.clear();
  neopixel.show();
  Serial.begin(9600);

  for (int i = 0; i < NUM_BUTTONS; i++) {
    buttons[i]->pressHandler(onButtonPress);
    buttons[i]->releaseHandler(onButtonRelease);
  }
}

void loop() {

  bool isPowerOn = (digitalRead(powerSwitch) == LOW);

  if (isPowerOn) {
    neopixel.setPixelColor(POWER_LED, 10, 10, 10); // LED #18 (index 17)
    neopixel.show();

    for (int i = 0; i < NUM_BUTTONS; i++) {
      buttons[i]->process();
    }

    // channel faders
    channel_1.update();
    channel_1_val = channel_1.getValue();
    channel_1_mapped = map(channel_1_val, 0, 1023, 0, 127);
    if (last_channel_1_mapped != channel_1_mapped) {
      usbMIDI.sendControlChange(1, abs(126-channel_1_mapped), 1);
      Serial.println(abs(126-channel_1_mapped));
      last_channel_1_mapped = channel_1_mapped;
    }

    channel_2.update();
    channel_2_val = channel_2.getValue();
    channel_2_mapped = map(channel_2_val, 0, 1023, 0, 127);
    if (last_channel_2_mapped != channel_2_mapped) {
      usbMIDI.sendControlChange(2, abs(126-channel_2_mapped), 1);
      Serial.println(abs(126-channel_2_mapped));
      last_channel_2_mapped = channel_2_mapped;
    }

    channel_3.update();
    channel_3_val = channel_3.getValue();
    channel_3_mapped = map(channel_3_val, 0, 1023, 0, 127);
    if (last_channel_3_mapped != channel_3_mapped) {
      usbMIDI.sendControlChange(3, abs(126-channel_3_mapped), 1);
      Serial.println(abs(126-channel_3_mapped));
      last_channel_3_mapped = channel_3_mapped;
    }

    channel_4.update();
    channel_4_val = channel_4.getValue();
    channel_4_mapped = map(channel_4_val, 0, 1023, 0, 127);
    if (last_channel_4_mapped != channel_4_mapped) {
      usbMIDI.sendControlChange(4, abs(126-channel_4_mapped), 1);
      Serial.println(abs(126-channel_4_mapped));
      last_channel_4_mapped = channel_4_mapped;
    }

    channel_5.update();
    channel_5_val = channel_5.getValue();
    channel_5_mapped = map(channel_5_val, 0, 1023, 0, 127);
    if (last_channel_5_mapped != channel_5_mapped) {
      usbMIDI.sendControlChange(5, abs(126-channel_5_mapped), 1);
      Serial.println(abs(126-channel_5_mapped));
      last_channel_5_mapped = channel_5_mapped;
    }

    channel_6.update();
    channel_6_val = channel_6.getValue();
    channel_6_mapped = map(channel_6_val, 0, 1023, 0, 127);
    if (last_channel_6_mapped != channel_6_mapped) {
      usbMIDI.sendControlChange(6, abs(126-channel_6_mapped), 1);
      Serial.println(abs(126-channel_6_mapped));
      last_channel_6_mapped = channel_6_mapped;
    }

    channel_7.update();
    channel_7_val = channel_7.getValue();
    channel_7_mapped = map(channel_7_val, 0, 1023, 0, 127);
    if (last_channel_7_mapped != channel_7_mapped) {
      usbMIDI.sendControlChange(7, abs(126-channel_7_mapped), 1);
      Serial.println(abs(126-channel_7_mapped));
      last_channel_7_mapped = channel_7_mapped;
    }

    channel_8.update();
    channel_8_val = channel_8.getValue();
    channel_8_mapped = map(channel_8_val, 0, 1023, 0, 127);
    if (last_channel_8_mapped != channel_8_mapped) {
      usbMIDI.sendControlChange(8, abs(126-channel_8_mapped), 1);
      Serial.println(abs(126-channel_8_mapped));
      last_channel_8_mapped = channel_8_mapped;
    }

    // master fader
    master.update();
    master_val = master.getValue();
    master_mapped = map(master_val, 0, 1023, 0, 127);
    if (last_master_mapped != master_mapped) {
      usbMIDI.sendControlChange(9, abs(126-master_mapped), 1);
      Serial.println(abs(126-master_mapped));
      last_master_mapped = master_mapped;
    }
  } else {
    neopixel.clear();
    neopixel.show();
  }
}

// button functions

//when button is pressed...
void onButtonPress(int _buttonNum) {

  //returning to beginning of loop if the button number is invalid
  if (_buttonNum < 0 || _buttonNum >= NUM_BUTTONS) return;

  //channel number cannot be equal to zero therefore adding one to the index value
  int channelNum = _buttonNum + 1;

  //toggles state on and off when button is pressed
  ledState[_buttonNum] = !ledState[_buttonNum];

  //if the button number is 16 then its the record led (i reversed them in my schematic and this is the only thing that worked)
  int ledIndex = (_buttonNum == 16) ? RECORD_LED : _buttonNum;

  //turning led on and off
  if (ledState[_buttonNum]) {
    neopixel.setPixelColor(ledIndex, 10, 10, 10);
  } else {
    neopixel.setPixelColor(ledIndex, 0, 0, 0);
  }
  neopixel.show();

  // sending midi cc values to control solo and mute buttons in logic
  if (_buttonNum < 8) {
    usbMIDI.sendControlChange(_buttonNum, 1, channelNum);
    Serial.print("mute button ");
    Serial.print(_buttonNum);
    Serial.println(" pressed");
  } else if (_buttonNum == 16) {
    usbMIDI.sendControlChange(_buttonNum, 1, channelNum);
    Serial.print("record button ");
    Serial.print(_buttonNum);
    Serial.println(" pressed");
  } else {
    usbMIDI.sendControlChange(_buttonNum, 1, channelNum);
    Serial.print("solo button ");
    Serial.print(_buttonNum);
    Serial.println(" pressed");
  }
}


//when button is released...
void onButtonRelease(int _buttonNum) {
  if (_buttonNum < 0 || _buttonNum >= NUM_BUTTONS) return;

  int channelNum = _buttonNum + 1;

  if (_buttonNum < 8) {
    usbMIDI.sendControlChange(_buttonNum, 0, channelNum);
    Serial.print("mute button ");
    Serial.print(_buttonNum);
    Serial.println(" released");
  } else if (_buttonNum == 16) {
    usbMIDI.sendControlChange(_buttonNum, 0, channelNum);
    Serial.print("record button ");
    Serial.print(_buttonNum);
    Serial.println(" released");
  } else {
    usbMIDI.sendControlChange(_buttonNum, 0, channelNum);
    Serial.print("solo button ");
    Serial.print(_buttonNum);
    Serial.println(" released");
  }
}
