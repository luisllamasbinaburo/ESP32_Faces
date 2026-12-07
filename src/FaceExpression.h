/***************************************************
Copyright (c) 2020 Luis Llamas
(www.luisllamas.es)

This program is free software: you can redistribute it and/or modify it under the terms of the GNU Affero General Public License as published by
the Free Software Foundation, either version 3 of the License, or (at your option) any later version.

This program is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU Affero General Public License for more details.

You should have received a copy of the GNU Affero General Public License along with this program.  If not, see <http://www.gnu.org/licenses
****************************************************/

#ifndef _FACEEXPRESSION_h
#define _FACEEXPRESSION_h

#include <Arduino.h>
#include "FaceEmotions.hpp"
#include "EyeShape.h"
#include "Eye.h"

class Face;

/**
 * Turns an emotion into a pair of eye shapes plus their idle motion.
 */
class FaceExpression
{
protected:
	Face&  _face;

public:
	FaceExpression(Face& face);

	// Stops the idle motion of both eyes
	void ClearVariations();

	// Transition to any emotion
	void GoTo(eEmotions emotion);

	// Transition to your own shapes. The left shape is mirrored automatically
	void GoTo(const EyeShape& right, const EyeShape& left, const EyeMotion& rightMotion = EyeMotion(), const EyeMotion& leftMotion = EyeMotion());

	// Shortcuts, kept for compatibility with version 2
	void GoTo_Normal() { GoTo(eEmotions::Normal); }
	void GoTo_Angry() { GoTo(eEmotions::Angry); }
	void GoTo_Glee() { GoTo(eEmotions::Glee); }
	void GoTo_Happy() { GoTo(eEmotions::Happy); }
	void GoTo_Sad() { GoTo(eEmotions::Sad); }
	void GoTo_Worried() { GoTo(eEmotions::Worried); }
	void GoTo_Focused() { GoTo(eEmotions::Focused); }
	void GoTo_Annoyed() { GoTo(eEmotions::Annoyed); }
	void GoTo_Surprised() { GoTo(eEmotions::Surprised); }
	void GoTo_Skeptic() { GoTo(eEmotions::Skeptic); }
	void GoTo_Frustrated() { GoTo(eEmotions::Frustrated); }
	void GoTo_Unimpressed() { GoTo(eEmotions::Unimpressed); }
	void GoTo_Sleepy() { GoTo(eEmotions::Sleepy); }
	void GoTo_Suspicious() { GoTo(eEmotions::Suspicious); }
	void GoTo_Squint() { GoTo(eEmotions::Squint); }
	void GoTo_Furious() { GoTo(eEmotions::Furious); }
	void GoTo_Scared() { GoTo(eEmotions::Scared); }
	void GoTo_Awe() { GoTo(eEmotions::Awe); }
	void GoTo_Love() { GoTo(eEmotions::Love); }
	void GoTo_Wince() { GoTo(eEmotions::Wince); }
	void GoTo_Wink() { GoTo(eEmotions::Wink); }
	void GoTo_Content() { GoTo(eEmotions::Content); }
	void GoTo_Starstruck() { GoTo(eEmotions::Starstruck); }
	void GoTo_Dazed() { GoTo(eEmotions::Dazed); }
	void GoTo_Fustrated() { GoTo_Frustrated(); } // Deprecated misspelling
};

#endif
