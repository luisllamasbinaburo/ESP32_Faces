/*
  ESP32_Faces - Benchmark
  Measures how long the library takes to draw a frame, for every emotion.

  By default it draws into a frame buffer in RAM, so it measures only the CPU
  work of the library (outline + fill) without any display. Open the Serial
  Monitor at 115200 baud.

  Set USE_U8G2 to 1 to also measure the real frame rate on a 128x64 SSD1306
  I2C OLED (the time to send the buffer over I2C is usually the bottleneck).

  Libraries: ESP32_Faces, SplineLib (and U8g2 if USE_U8G2 is 1)
*/

#define USE_U8G2 0

#include <ESP32_Faces.h>

#if USE_U8G2
#include <Wire.h>
#include <U8g2lib.h>
#include <canvas/U8g2Canvas.h>
U8G2_SSD1306_128X64_NONAME_F_HW_I2C u8g2(U8G2_R0, U8X8_PIN_NONE);
U8g2Canvas<U8G2> displayCanvas(u8g2);
#endif

// A 128x64 monochrome frame buffer in RAM. Behaves like a real display, but never sends anything
class BufferCanvas : public FaceCanvas
{
public:
	static const int16_t W = 128, H = 64;
	uint8_t buffer[W * H / 8];

	void clear(uint16_t color) override { memset(buffer, color ? 0xFF : 0, sizeof(buffer)); }

	void fillRect(int16_t x, int16_t y, int16_t w, int16_t h, uint16_t color) override
	{
		if (!clipRect(x, y, w, h, W, H)) return;
		for (int16_t j = y; j < y + h; j++)
			for (int16_t i = x; i < x + w; i++)
			{
				uint8_t& b = buffer[(j / 8) * W + i];
				if (color) b |= 1 << (j & 7); else b &= ~(1 << (j & 7));
			}
	}

	void fillTriangle(int16_t, int16_t, int16_t, int16_t, int16_t, int16_t, uint16_t) override {}
	void flush() override {}
};

BufferCanvas ramCanvas;

const int FRAMES = 100;

// Average time of a frame, in microseconds, while showing an emotion (with a transition)
float MeasureEmotion(Face& face, eEmotions emotion)
{
	face.GoToEmotion(eEmotions::Normal);
	face.Update();
	face.GoToEmotion(emotion);

	unsigned long start = micros();
	for (int i = 0; i < FRAMES; i++)
	{
		face.Update();
		if (i % 25 == 0) face.DoBlink();
	}
	return (float)(micros() - start) / FRAMES;
}

void RunBenchmark(FaceCanvas& canvas, const char* title)
{
	Face face(canvas, 128, 64, 40);
	face.RandomBehavior = false;
	face.RandomLook = false;
	face.RandomBlink = false;

	Serial.println();
	Serial.println(title);
	Serial.println(F("Emotion        us/frame   fps"));

	float total = 0;
	for (int e = 0; e < EMOTIONS_COUNT; e++)
	{
		float us = MeasureEmotion(face, (eEmotions)e);
		total += us;

		char line[48];
		snprintf(line, sizeof(line), "%-13s %9lu %6lu", GetEmotionName((eEmotions)e), (unsigned long)us, (unsigned long)(1e6 / us));
		Serial.println(line);
	}
	float avg = total / (int)EMOTIONS_COUNT;
	Serial.print(F("Average: "));
	Serial.print((unsigned long)avg);
	Serial.print(F(" us/frame = "));
	Serial.print((unsigned long)(1e6 / avg));
	Serial.println(F(" fps"));
}

// Time of the outline alone (splines), for one eye
void MeasureOutline()
{
	SplineVec2 outline[EyeDrawer::OutlinePoints];
	const int N = 1000;
	unsigned long start = micros();
	for (int i = 0; i < N; i++) EyeDrawer::BuildOutline(Shape_Heart.Points, outline);
	unsigned long us = micros() - start;

	Serial.println();
	Serial.print(F("Spline outline of one eye ("));
	Serial.print(EyeDrawer::OutlinePoints);
	Serial.print(F(" points): "));
	Serial.print((float)us / N);
	Serial.println(F(" us"));
}

void setup()
{
	Serial.begin(115200);
	delay(1000);

	Serial.println(F("ESP32_Faces benchmark"));
	MeasureOutline();
	RunBenchmark(ramCanvas, "Frame buffer in RAM (CPU only):");

#if USE_U8G2
	u8g2.begin();
	u8g2.setBusClock(400000);
	RunBenchmark(displayCanvas, "SSD1306 128x64 over I2C at 400 kHz (CPU + display):");
#endif

	Serial.println();
	Serial.println(F("Done"));
}

void loop()
{
}
