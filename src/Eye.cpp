/***************************************************
Copyright (c) 2020-2026 Luis Llamas
(www.luisllamas.es)

This program is free software: you can redistribute it and/or modify it under the terms of the GNU Affero General Public License as published by
the Free Software Foundation, either version 3 of the License, or (at your option) any later version.

This program is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU Affero General Public License for more details.

You should have received a copy of the GNU Affero General Public License along with this program.  If not, see <http://www.gnu.org/licenses
****************************************************/

#include "Eye.h"
#include "Face.h"

Eye::Eye(Face& face) : _face(face)
{
	SetShape(EyeQuad(20, -20, -20, 20, 20));
}

float Eye::Ease(float t)
{
	if (t <= 0) return 0;
	if (t >= 1) return 1;
	return t * t * (3 - 2 * t);
}

float Eye::Progress(unsigned long start, uint16_t duration) const
{
	if (duration == 0) return 1;
	unsigned long elapsed = millis() - start;
	if (elapsed >= duration) return 1;
	return (float)elapsed / duration;
}

void Eye::SetShape(const EyeShape& shape)
{
	Shape = shape;
	_from = shape;
	_to = shape;
	_transitionStart = millis() - TransitionTime;
}

void Eye::TransitionTo(const EyeShape& shape)
{
	_from = Shape;  // start from wherever we are, even in the middle of another transition
	_to = shape;
	_transitionStart = millis();
}

void Eye::LookAt(float moveX, float moveY, float scaleY)
{
	for (uint8_t i = 0; i < 3; i++) _lookFrom[i] = _look[i];
	_lookTo[0] = moveX;
	_lookTo[1] = moveY;
	_lookTo[2] = scaleY;
	_lookStart = millis();
}

void Eye::Blink()
{
	_blinkStart = millis();
	_blinking = true;
}

bool Eye::IsBlinking() const
{
	return _blinking;
}

// 0 = open, 1 = closed. Closes in 40 % of BlinkTime and opens in the rest
float Eye::BlinkAmount()
{
	if (!_blinking) return 0;
	float e = Progress(_blinkStart, BlinkTime);
	if (e >= 1)
	{
		_blinking = false;
		return 0;
	}
	float b = e < 0.4f ? e / 0.4f : 1.0f - (e - 0.4f) / 0.6f;
	return Ease(b);
}

void Eye::Update()
{
	// 1. Transition between shapes
	LerpEyeShape(_from, _to, Ease(Progress(_transitionStart, TransitionTime)), Shape);

	// 2. Look
	float t = Ease(Progress(_lookStart, LookTime));
	for (uint8_t i = 0; i < 3; i++) _look[i] = _lookFrom[i] + (_lookTo[i] - _lookFrom[i]) * t;

	// 3. Idle motion
	float wave = 0, waveY = 0;
	if (Motion.Period > 0)
	{
		float phase = (float)(millis() % Motion.Period) / Motion.Period;
		wave = sinf(phase * 2 * PI);
		waveY = sinf((phase - Motion.Phase) * 2 * PI);
	}
	float wobbleX = Motion.OffsetX * wave;
	float moveY = -_look[1] + Motion.OffsetY * waveY;

	// Vertical center of the shape, the blink collapses the eye around it
	float midY = 0, minX = Shape.Points[0].X, maxX = minX, minY = Shape.Points[0].Y, maxY = minY;
	for (uint8_t i = 0; i < EYE_SHAPE_POINTS; i++)
	{
		const EyePoint& p = Shape.Points[i];
		if (p.X < minX) minX = p.X;
		if (p.X > maxX) maxX = p.X;
		if (p.Y < minY) minY = p.Y;
		if (p.Y > maxY) maxY = p.Y;
	}
	midY = (minY + maxY) / 2;
	float midX = (minX + maxX) / 2;
	float width = maxX - minX;
	float height = maxY - minY;

	float scaleX = width > 1 ? 1.0f + Motion.Width * wave / width : 1.0f;
	float scaleY = _look[2] * (height > 1 ? 1.0f + Motion.Height * wave / height : 1.0f);

	// 4. Blink: flatten towards the middle line and widen a little
	float b = BlinkAmount();
	scaleY *= 1.0f - b * 0.94f;
	scaleX *= 1.0f + b * 0.15f;

	for (uint8_t i = 0; i < EYE_SHAPE_POINTS; i++)
	{
		const EyePoint& p = Shape.Points[i];
		float x = midX + (p.X - midX) * scaleX + wobbleX;
		float y = midY + (p.Y - midY) * scaleY + moveY;
		if (IsMirrored) x = -x;
		x += _look[0];  // looking moves both eyes the same way on screen
		_screen[i].X = CenterX + x * Scale;
		_screen[i].Y = CenterY + y * Scale;
		_screen[i].Round = p.Round;
	}
}

void Eye::Draw(FaceCanvas& canvas, int16_t clipHeight)
{
	Update();
	EyeDrawer::Draw(canvas, _screen, Foreground, clipHeight);
}
