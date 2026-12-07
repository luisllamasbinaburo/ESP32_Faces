/***************************************************
Copyright (c) 2020 Luis Llamas
(www.luisllamas.es)

This program is free software: you can redistribute it and/or modify it under the terms of the GNU Affero General Public License as published by
the Free Software Foundation, either version 3 of the License, or (at your option) any later version.

This program is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU Affero General Public License for more details.

You should have received a copy of the GNU Affero General Public License along with this program.  If not, see <http://www.gnu.org/licenses
****************************************************/

#ifndef _EYESHAPE_h
#define _EYESHAPE_h

#include <Arduino.h>

// Number of control points of every eye shape
#define EYE_SHAPE_POINTS 8

/**
 * One control point of an eye outline.
 *
 *   X, Y   Position, in pixels of a 40 px eye (it is scaled with the eye size).
 *          Origin at the center of the eye, Y grows downwards.
 *   Round  How round the outline is at this point: 0 = sharp corner, 1 = fully smooth.
 */
struct EyePoint
{
	float X;
	float Y;
	float Round;
};

/**
 * The outline of one eye: 8 control points, always in the same order, so that any
 * shape can morph smoothly into any other one.
 *
 * Shapes are designed for the RIGHT eye of the screen, where -X is the inner side
 * (towards the nose) and +X the outer side. The left eye is mirrored automatically.
 *
 *                 7 ---- 0 ---- 1
 *    inner (-X)   |             |   outer (+X)
 *                 6             2
 *                 |             |
 *                 5 ---- 4 ---- 3
 *
 * Each corner is drawn as a quadratic spline that is tangent to both edges, so
 * straight edges stay straight and Round decides how much of the corner is cut.
 */
struct EyeShape
{
	EyePoint Points[EYE_SHAPE_POINTS];
};

/**
 * Rounded quadrilateral, the base of most emotions.
 *
 * @param halfWidth    Half of the width of the eye
 * @param topInner     Y of the top corner on the inner side (towards the nose)
 * @param topOuter     Y of the top corner on the outer side
 * @param bottomOuter  Y of the bottom corner on the outer side
 * @param bottomInner  Y of the bottom corner on the inner side
 * @param roundTop     Roundness of the two top corners (0 sharp ... 1 round)
 * @param roundBottom  Roundness of the two bottom corners
 * @param offsetX      Move the whole eye (positive = outwards)
 * @param offsetY      Move the whole eye (positive = down)
 */
constexpr EyeShape EyeQuad(float halfWidth, float topInner, float topOuter, float bottomOuter, float bottomInner,
	float roundTop = 0.8f, float roundBottom = 0.8f, float offsetX = 0, float offsetY = 0)
{
	return EyeShape{ {
		{ offsetX,             offsetY + (topInner + topOuter) / 2,       1 },
		{ offsetX + halfWidth, offsetY + topOuter,                        roundTop },
		{ offsetX + halfWidth, offsetY + (topOuter + bottomOuter) / 2,    1 },
		{ offsetX + halfWidth, offsetY + bottomOuter,                     roundBottom },
		{ offsetX,             offsetY + (bottomOuter + bottomInner) / 2, 1 },
		{ offsetX - halfWidth, offsetY + bottomInner,                     roundBottom },
		{ offsetX - halfWidth, offsetY + (bottomInner + topInner) / 2,    1 },
		{ offsetX - halfWidth, offsetY + topInner,                        roundTop },
	} };
}

/**
 * Ellipse (or circle) with the given radii. The control octagon is a bit larger
 * than the ellipse because the smooth outline passes inside it (at ~92.5 %).
 */
constexpr EyeShape EyeEllipse(float radiusX, float radiusY, float offsetX = 0, float offsetY = 0)
{
	return EyeShape{ {
		{ offsetX,                           offsetY - radiusY * 1.0811f,          1 },
		{ offsetX + radiusX * 0.7645f,       offsetY - radiusY * 0.7645f,          1 },
		{ offsetX + radiusX * 1.0811f,       offsetY,                              1 },
		{ offsetX + radiusX * 0.7645f,       offsetY + radiusY * 0.7645f,          1 },
		{ offsetX,                           offsetY + radiusY * 1.0811f,          1 },
		{ offsetX - radiusX * 0.7645f,       offsetY + radiusY * 0.7645f,          1 },
		{ offsetX - radiusX * 1.0811f,       offsetY,                              1 },
		{ offsetX - radiusX * 0.7645f,       offsetY - radiusY * 0.7645f,          1 },
	} };
}

// Linear interpolation between two shapes (positions and roundness), t from 0 to 1
inline void LerpEyeShape(const EyeShape& from, const EyeShape& to, float t, EyeShape& result)
{
	for (uint8_t i = 0; i < EYE_SHAPE_POINTS; i++)
	{
		result.Points[i].X = from.Points[i].X + (to.Points[i].X - from.Points[i].X) * t;
		result.Points[i].Y = from.Points[i].Y + (to.Points[i].Y - from.Points[i].Y) * t;
		result.Points[i].Round = from.Points[i].Round + (to.Points[i].Round - from.Points[i].Round) * t;
	}
}

#endif
