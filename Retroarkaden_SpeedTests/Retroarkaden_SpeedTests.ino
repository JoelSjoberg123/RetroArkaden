#include <digitalWriteFast.h>
/*
img will be outputed to the monitor.
Will use shift register, get a pattern per row.
Will use decoder, get column to activate.

Note:
Decoder is standard high, so it will have to be on the negative side of the dot matrix.

*/
//Both are digital.
#define doShift 2
#define serialShiftOut 4


const uint8_t rowLenIn8 = 1;//8 leds/row/matrix
const uint8_t colLen = 8;
uint8_t img[rowLenIn8 * colLen] = {};
/*
Could make the array an array of uint8_t, where one uint8_t is one row of one dot matrix.
Probably better than one uint16_t, since the processor is an 8 bit processor.
*/
//5:MSb     8:LSb
const uint8_t amountOfDecoderPins = 3;
const uint8_t decoderPins[amountOfDecoderPins] = {5,6,7};//,8,9};
#define activateDecoder 10


void setup()
{
  Serial.begin(9600);
  pinModeFast(doShift, OUTPUT);
  pinModeFast(serialShiftOut, OUTPUT);
  digitalWriteFast(doShift, LOW);
  for(int i = 0; i < rowLenIn8 * colLen; i++)
  {
    img[i] = 0b0101-0101 << (i % 2);
  }

  pinMode(activateDecoder, OUTPUT);
  for(int i = 0; i < amountOfDecoderPins; i++)
  {
    pinModeFast(decoderPins[i], OUTPUT);
  }
  
}

void loop()
{
  PrintScreen();
}

void PrintScreen()
{
  for(int row = 0; row < colLen; row++)
  {
    PrintRow(row);
  }
}

void PrintRow(uint8_t row)
{
  ShiftInOneRow(row);
  for(int i = 0; i < amountOfDecoderPins; i++)
  {
    digitalWriteFast(decoderPins[i], bitRead(row, i));
  }

  digitalWriteFast(activateDecoder, HIGH);
  //Wait
  digitalWriteFast(activateDecoder, LOW);
}

void ShiftInOneRow(uint8_t row)
{
  //E.g: row = 0, start byte 0. row = 1, start byte 1(1 byte on first row).

  int startByte = row * rowLenIn8;

  for(int i = 0; i < rowLenIn8 * 8; i++)
  {
    digitalWriteFast(serialShiftOut, bitRead(img[startByte], i));
    digitalWriteFast(doShift, HIGH);
    //Wait
    digitalWriteFast(doShift, LOW);
  }
}
