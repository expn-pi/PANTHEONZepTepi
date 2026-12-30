#pragma once

#include "ColorInterpolator.h"

// The colors were adapted from PANTHEON's notation. They are more
// vivid here, as in drawings for children, and the black is
// lighter than the outline, so that the locks can be seen

class HairColorInterpolator : public ColorInterpolator
{
    public:

        HairColorInterpolator()
        {
            Color white = Color(1.0f, 1.0f, 1.0f);

            this->_addColors(-1.0f, white, white, white);

            Color blondYellow = Color(0.969f, 0.863f, 0.361f);

            Color blond = Color(0.937f, 0.733f, 0.31f);

            Color blondRed = Color(0.941f, 0.502f, 0.22f);

            this->_addColors(
                -0.75f, blondYellow, blond, blondRed
            );

            Color golden = Color(0.863f, 0.667f, 0.227f);

            Color lightBrown = Color(0.725f, 0.51f, 0.227f);

            Color red = Color(0.859f, 0.369f, 0.133f);

            this->_addColors(
                -0.4f, golden, lightBrown, red
            );

            Color brownYellow = Color(0.604f, 0.42f, 0.133f);

            Color brown = Color(0.408f, 0.235f, 0.118f);

            Color brownRed = Color(0.643f, 0.263f, 0.086f);

            this->_addColors(
                0.0f, brownYellow, brown, brownRed
            );

            Color darkYellow = Color(0.235f, 0.176f, 0.114f);

            Color dark = Color(0.188f, 0.106f, 0.063f);

            Color darkRed = Color(0.267f, 0.098f, 0.043f);

            this->_addColors(
                0.75f, darkYellow, dark, darkRed
            );

            Color black = Color(0.11f, 0.094f, 0.094f);

            this->_addColors(1.0f, black, black, black);
        }
};
