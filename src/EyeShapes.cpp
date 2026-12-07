/***************************************************
Copyright (c) 2020-2026 Luis Llamas
(www.luisllamas.es)

This program is free software: you can redistribute it and/or modify it under the terms of the GNU Affero General Public License as published by
the Free Software Foundation, either version 3 of the License, or (at your option) any later version.

This program is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU Affero General Public License for more details.

You should have received a copy of the GNU Affero General Public License along with this program.  If not, see <http://www.gnu.org/licenses
****************************************************/

#include "EyeShapes.h"

// All shapes are for the right eye of a 40 px eye: Y grows downwards, -X is the
// inner side. See EyeShape.h for the order of the points.

const EyeShape Shape_Normal          = EyeQuad(20, -20, -20, 20, 20, 0.8f, 0.8f);
const EyeShape Shape_Surprised       = EyeEllipse(24, 24);
const EyeShape Shape_Awe             = EyeEllipse(24, 19);
const EyeShape Shape_Angry           = EyeQuad(20, 0, -12, 12, 12, 0.15f, 1.0f);
const EyeShape Shape_Furious         = EyeQuad(20, 4, -18, 16, 16, 0.15f, 0.9f);
const EyeShape Shape_Annoyed         = EyeQuad(20, -4, -4, 10, 10, 0.1f, 1.0f);
const EyeShape Shape_Annoyed_Alt     = EyeQuad(20, 0, 0, 5, 5, 0.1f, 1.0f);
const EyeShape Shape_Frustrated      = EyeQuad(20, 2, 2, 14, 14, 0.1f, 1.0f, 2);
const EyeShape Shape_Sad             = EyeQuad(20, -8, 4, 10, 10, 0.15f, 1.0f);
const EyeShape Shape_Worried         = EyeQuad(20, -14, -6, 14, 14, 0.4f, 1.0f);
const EyeShape Shape_Worried_Alt     = EyeQuad(20, -20, -10, 16, 16, 0.4f, 1.0f);
const EyeShape Shape_Scared          = EyeQuad(20, -24, -16, 20, 20, 0.8f, 0.8f, -2);
const EyeShape Shape_Skeptic_Alt     = EyeQuad(20, -4, -12, 16, 16, 0.15f, 1.0f);
const EyeShape Shape_Suspicious      = EyeQuad(20, -12, -12, 10, 10, 0.8f, 0.3f);
const EyeShape Shape_Suspicious_Alt  = EyeQuad(20, -4, -10, 8, 8, 0.6f, 0.3f);
const EyeShape Shape_Unimpressed     = EyeQuad(20, -2, -2, 10, 10, 0.1f, 1.0f, 3);
const EyeShape Shape_Unimpressed_Alt = EyeQuad(20, -8, -8, 14, 14, 0.1f, 1.0f, 3);
const EyeShape Shape_Focused         = EyeQuad(20, -5, -10, 7, 7, 0.3f, 0.2f);
const EyeShape Shape_Squint          = EyeQuad(18, -18, -18, 16, 16, 0.8f, 0.8f, -8);
const EyeShape Shape_Squint_Alt      = EyeQuad(10, -8, -8, 10, 10, 0.8f, 0.8f, 4);
const EyeShape Shape_Sleepy          = EyeQuad(20, -6, 0, 8, 4, 0.5f, 0.5f, 0, 2);
const EyeShape Shape_Sleepy_Alt      = EyeQuad(20, -3, 2, 6, 2, 0.5f, 0.5f, 0, 2);
const EyeShape Shape_Closed          = EyeQuad(22, -1, -1, 1, 1, 1.0f, 1.0f, 0, 4);

// Arch "^": smooth all around, with the bottom pushed up
const EyeShape Shape_Happy = { {
	{ 0, -13, 1 }, { 18, -11, 1 }, { 24, 4, 1 }, { 16, 8, 1 },
	{ 0, -2, 1 }, { -16, 8, 1 }, { -24, 4, 1 }, { -18, -11, 1 } } };

const EyeShape Shape_Glee = { {
	{ 0, -16, 1 }, { 18, -14, 1 }, { 24, 4, 1 }, { 16, 5, 1 },
	{ 0, -8, 1 }, { -16, 5, 1 }, { -24, 4, 1 }, { -18, -14, 1 } } };

// Sharp notch on top and sharp tip at the bottom
const EyeShape Shape_Heart = { {
	{ 0, -12, 0 }, { 12, -24, 1 }, { 26, -12, 1 }, { 18, 6, 0.6f },
	{ 0, 22, 0 }, { -18, 6, 0.6f }, { -26, -12, 1 }, { -12, -24, 1 } } };

// "<" pointing to the nose (the left eye becomes ">"): >_<
const EyeShape Shape_Chevron = { {
	{ 0, -11, 1 }, { 22, -20, 0.4f }, { 20, -10, 0.4f }, { -2, 0, 0.1f },
	{ 20, 10, 0.4f }, { 22, 20, 0.4f }, { 0, 11, 1 }, { -22, 0, 0.2f } } };

// Four-pointed sparkle
const EyeShape Shape_Sparkle = { {
	{ 0, -25, 0.1f }, { 5, -5, 0.6f }, { 25, 0, 0.1f }, { 5, 5, 0.6f },
	{ 0, 25, 0.1f }, { -5, 5, 0.6f }, { -25, 0, 0.1f }, { -5, -5, 0.6f } } };
