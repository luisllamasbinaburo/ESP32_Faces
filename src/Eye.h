/***************************************************
Copyright (c) 2020-2026 Luis Llamas
(www.luisllamas.es)

This program is free software: you can redistribute it and/or modify it under the terms of the GNU Affero General Public License as published by
the Free Software Foundation, either version 3 of the License, or (at your option) any later version.

This program is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU Affero General Public License for more details.

You should have received a copy of the GNU Affero General Public License along with this program.  If not, see <http://www.gnu.org/licenses
****************************************************/

#ifndef _EYE_h
#define _EYE_h

#include <Arduino.h>

#include "EyeShape.h"
#include "EyeDrawer.h"
#include "FaceCanvas.h"

class Face;

/**
 * Continuous "idle" motion of an eye while it holds an emotion, a sine wave.
 * Amplitudes are in pixels of a 40 px eye.
 */
struct EyeMotion
{
	float OffsetX = 0;     // horizontal wobble
	float OffsetY = 0;     // vertical wobble (bouncing)
	float Width = 0;       // width "breathing"
	float Height = 0;      // height "breathing"
	uint16_t Period = 1000; // ms
	float Phase = 0;       // 0 ... 1, delay of OffsetY with respect to OffsetX (0.25 = circles)
};

/**
 * One eye. Every frame its shape goes through these steps, all of them operating
 * on the 8 control points:
 *
 *   transition (morph between shapes) -> idle motion -> look (move and scale)
 *   -> blink (flatten) -> mirror (left eye) -> scale and move to the screen
 */
class Eye
{
public:
	Eye(Face& face);

	uint16_t Foreground = FACE_CYAN;

	int16_t CenterX = 0;
	int16_t CenterY = 0;
	bool IsMirrored = false;

	// Shapes are designed for 40 px eyes. Scale = EyeSize / 40
	float Scale = 1.0f;

	// Durations, in milliseconds
	uint16_t TransitionTime = 400;
	uint16_t LookTime = 200;
	uint16_t BlinkTime = 180;

	EyeMotion Motion;

	// Current (animated) shape
	EyeShape Shape;

	// Change the shape right now, or morph to it in TransitionTime
	void SetShape(const EyeShape& shape);
	void TransitionTo(const EyeShape& shape);

	// Move the eye (pixels of a 40 px eye, +Y is up) and scale its height, animated in LookTime
	void LookAt(float moveX, float moveY, float scaleY);

	void Blink();
	bool IsBlinking() const;

	// Control points in screen coordinates for the current frame (after Update)
	const EyePoint* GetScreenPoints() const { return _screen; }

	void Update();
	void Draw(FaceCanvas& canvas, int16_t clipHeight);

protected:
	Face& _face;

	EyeShape _from;
	EyeShape _to;
	unsigned long _transitionStart = 0;

	float _lookFrom[3] = { 0, 0, 1 };
	float _lookTo[3] = { 0, 0, 1 };
	float _look[3] = { 0, 0, 1 };
	unsigned long _lookStart = 0;

	unsigned long _blinkStart = 0;
	bool _blinking = false;

	EyePoint _screen[EYE_SHAPE_POINTS];

	static float Ease(float t);
	float Progress(unsigned long start, uint16_t duration) const;
	float BlinkAmount();
};

#endif
