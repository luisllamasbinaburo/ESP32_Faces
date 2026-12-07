/***************************************************
Copyright (c) 2020 Luis Llamas
(www.luisllamas.es)

This program is free software: you can redistribute it and/or modify it under the terms of the GNU Affero General Public License as published by
the Free Software Foundation, either version 3 of the License, or (at your option) any later version.

This program is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU Affero General Public License for more details.

You should have received a copy of the GNU Affero General Public License along with this program.  If not, see <http://www.gnu.org/licenses
****************************************************/

#include "FaceExpression.h"
#include "Face.h"
#include "EyeShapes.h"

FaceExpression::FaceExpression(Face& face) : _face(face)
{
}

void FaceExpression::ClearVariations()
{
	_face.RightEye.Motion = EyeMotion();
	_face.LeftEye.Motion = EyeMotion();
}

void FaceExpression::GoTo(const EyeShape& right, const EyeShape& left, const EyeMotion& rightMotion, const EyeMotion& leftMotion)
{
	_face.RightEye.Motion = rightMotion;
	_face.LeftEye.Motion = leftMotion;
	_face.RightEye.TransitionTo(right);
	_face.LeftEye.TransitionTo(left);
}

// Idle motion helpers
static EyeMotion Breathe(float width, float height, uint16_t period)
{
	EyeMotion m;
	m.Width = width;
	m.Height = height;
	m.Period = period;
	return m;
}

static EyeMotion Bounce(float offsetY, uint16_t period)
{
	EyeMotion m;
	m.OffsetY = offsetY;
	m.Period = period;
	return m;
}

static EyeMotion Circle(float radius, uint16_t period)
{
	EyeMotion m;
	m.OffsetX = radius;
	m.OffsetY = radius;
	m.Period = period;
	m.Phase = 0.25f;
	return m;
}

void FaceExpression::GoTo(eEmotions emotion)
{
	const EyeMotion still;

	switch (emotion)
	{
	case eEmotions::Normal:      GoTo(Shape_Normal, Shape_Normal, Breathe(1, 3, 1000), Breathe(2, 2, 1000)); break;
	case eEmotions::Angry:       GoTo(Shape_Angry, Shape_Angry, Bounce(1, 300), Bounce(1, 300)); break;
	case eEmotions::Glee:        GoTo(Shape_Glee, Shape_Glee, Bounce(2.5f, 300), Bounce(2.5f, 300)); break;
	case eEmotions::Happy:       GoTo(Shape_Happy, Shape_Happy); break;
	case eEmotions::Sad:         GoTo(Shape_Sad, Shape_Sad); break;
	case eEmotions::Worried:     GoTo(Shape_Worried, Shape_Worried_Alt); break;
	case eEmotions::Focused:     GoTo(Shape_Focused, Shape_Focused); break;
	case eEmotions::Annoyed:     GoTo(Shape_Annoyed, Shape_Annoyed_Alt); break;
	case eEmotions::Surprised:   GoTo(Shape_Surprised, Shape_Surprised); break;
	case eEmotions::Skeptic:     GoTo(Shape_Normal, Shape_Skeptic_Alt); break;
	case eEmotions::Frustrated:  GoTo(Shape_Frustrated, Shape_Frustrated); break;
	case eEmotions::Unimpressed: GoTo(Shape_Unimpressed, Shape_Unimpressed_Alt); break;
	case eEmotions::Sleepy:      GoTo(Shape_Sleepy, Shape_Sleepy_Alt); break;
	case eEmotions::Suspicious:  GoTo(Shape_Suspicious, Shape_Suspicious_Alt); break;
	case eEmotions::Squint:      GoTo(Shape_Squint, Shape_Squint_Alt, still, Circle(3, 1600)); break;
	case eEmotions::Furious:     GoTo(Shape_Furious, Shape_Furious, Bounce(0.7f, 120), Bounce(0.7f, 120)); break;
	case eEmotions::Scared:      GoTo(Shape_Scared, Shape_Scared, Circle(0.7f, 150), Circle(0.7f, 150)); break;
	case eEmotions::Awe:         GoTo(Shape_Awe, Shape_Awe, Breathe(2, 2, 1400), Breathe(2, 2, 1400)); break;
	case eEmotions::Love:        GoTo(Shape_Heart, Shape_Heart, Breathe(3, 3, 600), Breathe(3, 3, 600)); break;
	case eEmotions::Wince:       GoTo(Shape_Chevron, Shape_Chevron, Bounce(0.7f, 150), Bounce(0.7f, 150)); break;
	case eEmotions::Wink:        GoTo(Shape_Normal, Shape_Happy); break;
	case eEmotions::Content:     GoTo(Shape_Happy, Shape_Unimpressed); break;
	case eEmotions::Starstruck:  GoTo(Shape_Sparkle, Shape_Sparkle, Breathe(4, 4, 700), Breathe(4, 4, 700)); break;
	case eEmotions::Dazed:       GoTo(EyeEllipse(21, 21), EyeEllipse(13, 13, 2, -4), Circle(3, 1200), Circle(5, 900)); break;
	default: break;
	}
}
