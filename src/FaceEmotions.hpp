/***************************************************
Copyright (c) 2020 Luis Llamas
(www.luisllamas.es)

This program is free software: you can redistribute it and/or modify it under the terms of the GNU Affero General Public License as published by
the Free Software Foundation, either version 3 of the License, or (at your option) any later version.

This program is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU Affero General Public License for more details.

You should have received a copy of the GNU Affero General Public License along with this program.  If not, see <http://www.gnu.org/licenses
****************************************************/

#ifndef _FACEEMOTIONS_h
#define _FACEEMOTIONS_h

#include <Arduino.h>

enum eEmotions
{
	Normal,
	Angry,
	Glee,
	Happy,
	Sad,
	Worried,
	Focused,
	Annoyed,
	Surprised,
	Skeptic,
	Frustrated,
	Fustrated = Frustrated, // Deprecated misspelling, kept for backwards compatibility
	Unimpressed,
	Sleepy,
	Suspicious,
	Squint,
	Furious,
	Scared,
	Awe,
	// New in version 3
	Love,
	Wince,
	Wink,
	Content,
	Starstruck,
	Dazed,
	EMOTIONS_COUNT
};

// Human readable name of an emotion ("Normal", "Angry"...)
inline const char* GetEmotionName(eEmotions emotion)
{
	static const char* const names[] = {
		"Normal", "Angry", "Glee", "Happy", "Sad", "Worried", "Focused", "Annoyed", "Surprised",
		"Skeptic", "Frustrated", "Unimpressed", "Sleepy", "Suspicious", "Squint", "Furious", "Scared", "Awe",
		"Love", "Wince", "Wink", "Content", "Starstruck", "Dazed"
	};
	if (emotion < 0 || emotion >= EMOTIONS_COUNT) return "";
	return names[emotion];
}

#endif

