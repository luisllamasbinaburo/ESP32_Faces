// ESP32_Faces simulator
// Runs the real library code on a PC and records animated GIFs of the face.
// Used to generate the images of the README, and handy to design new presets without hardware.
//
//   face_sim [output_folder]

#include <cstdio>
#include <string>
#include <vector>
#include <functional>

#include "Face.h"
#include "SimCanvas.h"
#include "GifWriter.h"

unsigned long g_simMillis = 1000;

static uint32_t Rgb565To888(uint16_t c)
{
	uint32_t r = (c >> 11) & 0x1F, g = (c >> 5) & 0x3F, b = c & 0x1F;
	return ((r * 255 / 31) << 16) | ((g * 255 / 63) << 8) | (b * 255 / 31);
}

// Records what a Face draws on a SimCanvas into a GIF
class Recorder
{
public:
	static const int FrameMs = 30;

	Recorder(const std::string& path, Face& face, SimCanvas& canvas, int scale, uint16_t eye, uint16_t background, std::vector<uint16_t> extra = {})
		: _face(face), _canvas(canvas), _eye(eye), _background(background)
	{
		face.SetColor(eye, background);
		_colors = { background, eye };
		for (auto c : extra) _colors.push_back(c);
		std::vector<uint32_t> palette;
		for (auto c : _colors) palette.push_back(Rgb565To888(c));
		if (!_gif.Open(path.c_str(), canvas.Width, canvas.Height, scale, palette))
			printf("Cannot write %s\n", path.c_str());
		else
			printf("Writing %s\n", path.c_str());
	}

	// Lets the face run on its own for some time, recording every frame
	void Run(unsigned long ms, const std::function<void()>& overlay = nullptr)
	{
		for (unsigned long t = 0; t < ms; t += FrameMs)
		{
			_face.Update();
			if (overlay) overlay();
			Capture();
			SimAdvance(FrameMs);
		}
	}

	void Capture()
	{
		std::vector<uint8_t> indices(_canvas.Pixels.size());
		for (size_t i = 0; i < indices.size(); i++)
		{
			indices[i] = 1;
			for (size_t k = 0; k < _colors.size(); k++)
				if (_canvas.Pixels[i] == _colors[k]) { indices[i] = (uint8_t)k; break; }
		}
		_gif.AddFrame(indices, FrameMs / 10);
	}

	void Close() { _gif.Close(); }

private:
	Face& _face;
	SimCanvas& _canvas;
	uint16_t _eye;
	uint16_t _background;
	GifWriter _gif;
	std::vector<uint16_t> _colors;
};

// One GIF per emotion: normal -> emotion (with a blink) -> normal, loops seamlessly
static void RecordEmotion(const std::string& folder, eEmotions emotion)
{
	SimCanvas canvas(128, 64);
	Face face(canvas, 128, 64, 40);
	face.RandomBehavior = false;
	face.RandomLook = false;
	face.RandomBlink = false;
	face.GoToEmotion(eEmotions::Normal);
	SimAdvance(1000);
	face.Update();

	std::string name = GetEmotionName(emotion);
	for (auto& ch : name) ch = (char)tolower(ch);
	Recorder rec(folder + "/emotion_" + name + ".gif", face, canvas, 2, FACE_CYAN, FACE_BLACK);

	rec.Run(500);
	face.GoToEmotion(emotion);
	rec.Run(1400);
	face.DoBlink();
	rec.Run(1100);
	face.GoToEmotion(eEmotions::Normal);
	rec.Run(700);
	rec.Close();
}

// The hero animation of the README
static void RecordDemo(const std::string& folder, int width, int height, int eyeSize, int scale, uint16_t eye, const char* file)
{
	SimCanvas canvas(width, height);
	Face face(canvas, width, height, eyeSize);
	face.RandomBehavior = false;
	face.RandomLook = false;
	face.RandomBlink = false;
	face.GoToEmotion(eEmotions::Normal);
	SimAdvance(1000);
	face.Update();

	Recorder rec(folder + "/" + file, face, canvas, scale, eye, FACE_BLACK);

	struct Step { std::function<void()> action; unsigned long ms; };
	std::vector<Step> script = {
		{ [&] {}, 600 },
		{ [&] { face.DoBlink(); }, 500 },
		{ [&] { face.LookAt(-0.8f, 0.3f); }, 700 },
		{ [&] { face.LookAt(0.8f, 0.3f); }, 700 },
		{ [&] { face.LookFront(); }, 300 },
		{ [&] { face.GoToEmotion(eEmotions::Happy); }, 1200 },
		{ [&] { face.GoToEmotion(eEmotions::Love); }, 1300 },
		{ [&] { face.GoToEmotion(eEmotions::Glee); }, 1000 },
		{ [&] { face.GoToEmotion(eEmotions::Surprised); }, 900 },
		{ [&] { face.GoToEmotion(eEmotions::Suspicious); face.LookAt(-0.6f, 0); }, 1200 },
		{ [&] { face.LookAt(0.6f, 0); }, 900 },
		{ [&] { face.LookFront(); face.GoToEmotion(eEmotions::Angry); }, 1200 },
		{ [&] { face.GoToEmotion(eEmotions::Furious); }, 900 },
		{ [&] { face.GoToEmotion(eEmotions::Wince); }, 1000 },
		{ [&] { face.GoToEmotion(eEmotions::Sad); face.LookAt(0, -0.6f); }, 1400 },
		{ [&] { face.GoToEmotion(eEmotions::Worried); face.LookFront(); }, 1100 },
		{ [&] { face.GoToEmotion(eEmotions::Sleepy); face.LookAt(0, -0.3f); }, 1400 },
		{ [&] { face.GoToEmotion(eEmotions::Starstruck); face.LookFront(); }, 1200 },
		{ [&] { face.GoToEmotion(eEmotions::Wink); }, 1000 },
		{ [&] { face.GoToEmotion(eEmotions::Normal); }, 500 },
		{ [&] { face.DoBlink(); }, 600 },
	};

	for (auto& step : script)
	{
		step.action();
		rec.Run(step.ms);
	}
	rec.Close();
}

static void SetPixel(SimCanvas& c, int x, int y, uint16_t col)
{
	if (x >= 0 && y >= 0 && x < c.Width && y < c.Height) c.Pixels[y * c.Width + x] = col;
}

static void DottedLine(SimCanvas& c, int x0, int y0, int x1, int y1, uint16_t col)
{
	int dx = abs(x1 - x0), sx = x0 < x1 ? 1 : -1, dy = -abs(y1 - y0), sy = y0 < y1 ? 1 : -1, err = dx + dy;
	while (true)
	{
		if (((x0 + y0) & 1) == 0) SetPixel(c, x0, y0, col);
		if (x0 == x1 && y0 == y1) break;
		int e2 = 2 * err;
		if (e2 >= dy) { err += dy; x0 += sx; }
		if (e2 <= dx) { err += dx; y0 += sy; }
	}
}

// One big eye with its 8 control points, morphing through some shapes (for "How it works")
static void RecordControlPoints(const std::string& folder)
{
	const uint16_t grey = 0x7BEF, dot = FACE_ORANGE;
	SimCanvas canvas(200, 120);
	Face face(canvas, 200, 120, 100);
	face.RandomBehavior = false;
	face.RandomLook = false;
	face.RandomBlink = false;
	face.RightEye.CenterX = 100;

	// Draw only the right eye, centered, with its control polygon
	auto overlay = [&] {
		canvas.clear(FACE_BLACK);
		face.RightEye.CenterX = 100;
		face.RightEye.CenterY = 60;
		face.RightEye.Draw(canvas, canvas.Height);
		const EyePoint* p = face.RightEye.GetScreenPoints();
		for (int i = 0; i < EYE_SHAPE_POINTS; i++)
		{
			const EyePoint& a = p[i];
			const EyePoint& b = p[(i + 1) % EYE_SHAPE_POINTS];
			DottedLine(canvas, (int)a.X, (int)a.Y, (int)b.X, (int)b.Y, grey);
		}
		for (int i = 0; i < EYE_SHAPE_POINTS; i++)
			for (int dy = -2; dy <= 2; dy++)
				for (int dx = -2; dx <= 2; dx++)
					if (dx * dx + dy * dy <= 5) SetPixel(canvas, (int)p[i].X + dx, (int)p[i].Y + dy, dot);
	};

	Recorder rec(folder + "/control_points.gif", face, canvas, 2, FACE_CYAN, FACE_BLACK, { grey, dot });
	eEmotions steps[] = { eEmotions::Normal, eEmotions::Happy, eEmotions::Angry, eEmotions::Love,
		eEmotions::Surprised, eEmotions::Wince, eEmotions::Starstruck, eEmotions::Sad };
	for (auto e : steps)
	{
		face.Expression.GoTo(e);
		face.RightEye.Motion = EyeMotion();  // keep it still, easier to follow
		rec.Run(1100, overlay);
	}
	rec.Close();
}

// Let the automatic behaviour run for a long (simulated) time as a smoke test
static bool StressTest()
{
	SimCanvas canvas(128, 64);
	Face face(canvas, 128, 64, 40);
	for (int e = 0; e < EMOTIONS_COUNT; e++) face.Behavior.SetEmotion((eEmotions)e, 1.0f);

	int counts[EMOTIONS_COUNT] = {};
	for (int i = 0; i < 20000; i++)
	{
		face.Update();
		SimAdvance(30);
		counts[face.Behavior.CurrentEmotion]++;
	}
	int used = 0;
	for (int e = 0; e < EMOTIONS_COUNT; e++) if (counts[e] > 0) used++;
	printf("Stress test: %d frames drawn, %d/%d emotions shown\n", canvas.Frames, used, (int)EMOTIONS_COUNT);
	return used == EMOTIONS_COUNT;
}

int main(int argc, char** argv)
{
	std::string folder = argc > 1 ? argv[1] : ".";
	srand(42);

	if (!StressTest()) { printf("Stress test FAILED\n"); return 1; }

	RecordDemo(folder, 160, 80, 40, 3, FACE_CYAN, "demo.gif");
	RecordDemo(folder, 128, 64, 40, 3, FACE_WHITE, "demo_oled.gif");

	for (int e = 0; e < EMOTIONS_COUNT; e++) RecordEmotion(folder, (eEmotions)e);
	RecordControlPoints(folder);

	return 0;
}
