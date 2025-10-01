#pragma once


namespace GameConst
{
	inline constexpr int SCREENWIDTH = 1024;
	inline constexpr int SCREENHEIGHT = 1024;

	// This is just a unit size. Any graphics entity must multiply its literal size/value by this constant so everything stays proportional with the screen width size.
	// I know it's not ideal since it doesn't account for the screen height but I will address this on a later stage. 
	// it is also internally used by animation and helper classes for many space-related puroposes.
	// This way you can change the screen res. constants without breaking the game logic/layout.
	inline constexpr float unitSize = SCREENWIDTH / 100.0f;
}
