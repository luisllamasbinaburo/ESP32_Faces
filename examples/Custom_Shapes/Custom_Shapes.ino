/*
  ESP32_Faces - Custom shapes
  Design your own eyes. Every eye is 8 control points, each one with a position
  and a roundness (0 = sharp corner, 1 = smooth). The face morphs smoothly
  between any two shapes.

  Shapes are for the RIGHT eye of a 40 px eye: origin at its center, Y grows
  downwards and -X is the inner side (towards the nose). The left eye is mirrored.

        7 ---- 0 ---- 1
        |             |
        6   (0, 0)    2
        |             |
        5 ---- 4 ---- 3

  Hardware: ESP32 + 128x64 SSD1306 I2C OLED (SDA 21, SCL 22). Any display works,
  see the other examples.

  Libraries: ESP32_Faces, SplineLib, U8g2
*/

#include <Wire.h>
#include <U8g2lib.h>
#include <ESP32_Faces.h>
#include <canvas/U8g2Canvas.h>

U8G2_SSD1306_128X64_NONAME_F_HW_I2C u8g2(U8G2_R0, U8X8_PIN_NONE);
U8g2Canvas<U8G2> canvas(u8g2);
Face face(canvas, 128, 64, 40);

// 1. Point by point: a drop / tear shape, sharp at the top
const EyeShape Drop = { {
	{   0, -24, 0   },   // 0 top: sharp tip
	{   8, -10, 1   },   // 1
	{  18,   6, 1   },   // 2
	{  12,  18, 1   },   // 3
	{   0,  22, 1   },   // 4
	{ -12,  18, 1   },   // 5
	{ -18,   6, 1   },   // 6
	{  -8, -10, 1   },   // 7
} };

// 2. With the helpers:
//    EyeQuad(halfWidth, topInner, topOuter, bottomOuter, bottomInner, roundTop, roundBottom, offsetX, offsetY)
//    EyeEllipse(radiusX, radiusY, offsetX, offsetY)
const EyeShape Slit = EyeQuad(22, -3, -3, 3, 3, 1, 1);   // thin and fully round
const EyeShape Box  = EyeQuad(16, -16, -16, 16, 16, 0, 0); // square with sharp corners
const EyeShape Big  = EyeEllipse(18, 26);                // tall oval

void setup()
{
	u8g2.begin();
	u8g2.setBusClock(400000);

	// We choose the shapes ourselves, but keep blinking and looking around
	face.RandomBehavior = false;
}

void loop()
{
	static unsigned long last = 0;
	static int step = 0;

	if (millis() - last > 2000)
	{
		last = millis();
		switch (step++ % 6)
		{
		case 0: face.GoToShape(Drop); break;
		case 1: face.GoToShape(Slit); break;
		case 2: face.GoToShape(Box); break;
		case 3: face.GoToShape(Big); break;
		case 4: face.GoToShape(Big, Box); break;                 // a different shape on each eye
		case 5: face.GoToShape(Shape_Heart, Shape_Happy); break; // mix the built-in shapes
		}
	}

	face.Update();
}
