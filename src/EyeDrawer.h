/***************************************************
Copyright (c) 2020-2026 Luis Llamas
(www.luisllamas.es)

This program is free software: you can redistribute it and/or modify it under the terms of the GNU Affero General Public License as published by
the Free Software Foundation, either version 3 of the License, or (at your option) any later version.

This program is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU Affero General Public License for more details.

You should have received a copy of the GNU Affero General Public License along with this program.  If not, see <http://www.gnu.org/licenses
****************************************************/

#ifndef _EYEDRAWER_h
#define _EYEDRAWER_h

#include <Arduino.h>
#include "utility/SplineLib.h"

#include "EyeShape.h"
#include "FaceCanvas.h"

// Points sampled along each rounded corner. Lower it to draw faster on slow boards,
// raise it for very big eyes. Define it before including the library to change it.
#ifndef EYE_CORNER_SAMPLES
#define EYE_CORNER_SAMPLES 6
#endif

/**
 * Draws one eye from its control points, already in screen coordinates.
 *
 * Every corner P is a clamped quadratic spline A -> P -> B (a Bezier curve tangent
 * to both edges), where A and B lie on the edges at Round * half the edge length.
 * The outline is then filled with horizontal runs (FaceCanvas::fillRect), so it
 * works on any display, colour or monochrome.
 */
class EyeDrawer
{
public:
	static const uint8_t OutlinePoints = EYE_SHAPE_POINTS * (EYE_CORNER_SAMPLES + 1);

	// Builds the sampled outline. Returns the number of points written to "outline"
	static uint8_t BuildOutline(const EyePoint* points, SplineVec2* outline)
	{
		uint8_t n = 0;
		for (uint8_t i = 0; i < EYE_SHAPE_POINTS; i++)
		{
			const EyePoint& p = points[i];
			const EyePoint& prev = points[(i + EYE_SHAPE_POINTS - 1) % EYE_SHAPE_POINTS];
			const EyePoint& next = points[(i + 1) % EYE_SHAPE_POINTS];

			float r = p.Round < 0 ? 0 : (p.Round > 1 ? 1 : p.Round);
			r *= 0.5f;

			SplineVec2 corner[3] = {
				SplineVec2(p.X + (prev.X - p.X) * r, p.Y + (prev.Y - p.Y) * r),
				SplineVec2(p.X, p.Y),
				SplineVec2(p.X + (next.X - p.X) * r, p.Y + (next.Y - p.Y) * r)
			};

			Spline<SplineVec2, 2> arc(corner, 3, SplineType::Clamped);
			for (uint8_t k = 0; k <= EYE_CORNER_SAMPLES; k++)
				outline[n++] = arc.eval((float)k / EYE_CORNER_SAMPLES);
		}
		return n;
	}

	// Draws the eye. Rows outside [0, clipHeight) are skipped
	static void Draw(FaceCanvas& canvas, const EyePoint* points, uint16_t color, int16_t clipHeight)
	{
		SplineVec2 outline[OutlinePoints];
		uint8_t count = BuildOutline(points, outline);
		FillPolygon(canvas, outline, count, color, clipHeight);
	}

	// Even-odd scan line fill of a closed polygon, sampling each row at its center
	static void FillPolygon(FaceCanvas& canvas, const SplineVec2* poly, uint8_t count, uint16_t color, int16_t clipHeight)
	{
		if (count < 3) return;

		float minY = poly[0].y, maxY = poly[0].y;
		for (uint8_t i = 1; i < count; i++)
		{
			if (poly[i].y < minY) minY = poly[i].y;
			if (poly[i].y > maxY) maxY = poly[i].y;
		}

		int16_t y0 = (int16_t)floorf(minY);
		int16_t y1 = (int16_t)ceilf(maxY);
		if (y0 < 0) y0 = 0;
		if (y1 > clipHeight - 1) y1 = clipHeight - 1;

		const uint8_t MaxCrossings = 16;
		float xs[MaxCrossings];

		for (int16_t y = y0; y <= y1; y++)
		{
			float yc = y + 0.5f;
			uint8_t n = 0;
			for (uint8_t i = 0, j = count - 1; i < count; j = i++)
			{
				const SplineVec2& a = poly[i];
				const SplineVec2& b = poly[j];
				if ((a.y <= yc) != (b.y <= yc) && n < MaxCrossings)
					xs[n++] = a.x + (yc - a.y) * (b.x - a.x) / (b.y - a.y);
			}

			// Insertion sort: there are only a few crossings per row
			for (uint8_t i = 1; i < n; i++)
			{
				float v = xs[i];
				int8_t j = i - 1;
				while (j >= 0 && xs[j] > v) { xs[j + 1] = xs[j]; j--; }
				xs[j + 1] = v;
			}

			for (uint8_t k = 0; k + 1 < n; k += 2)
			{
				int16_t xa = (int16_t)lroundf(xs[k]);
				int16_t xb = (int16_t)lroundf(xs[k + 1]);
				if (xb > xa) canvas.fillRect(xa, y, xb - xa, 1, color);
			}
		}
	}
};

#endif
