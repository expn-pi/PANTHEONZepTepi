#pragma once

#include "ColorInterpolator.h"

// The colors come from PANTHEON's notation. Only the reddish
// brown is different (there, it is #7A3A22), because it looked
// red in the drawings of this program

class EyesColorInterpolator : public ColorInterpolator
{
    public:

        EyesColorInterpolator()
        {
            Color blueGreen = Color(0.361f, 0.604f, 0.592f);

            Color blue = Color(0.353f, 0.549f, 0.722f);

            Color gray = Color(0.553f, 0.6f, 0.643f);

            this->_addColors(
                -1.0f, blueGreen, blue, gray
            );

            Color green = Color(0.435f, 0.545f, 0.271f);

            Color hazel = Color(0.545f, 0.482f, 0.29f);

            Color brownGray = Color(0.549f, 0.459f, 0.4f);

            this->_addColors(
                -0.5f, green, hazel, brownGray
            );

            Color amber = Color(0.592f, 0.416f, 0.122f);

            Color brown = Color(0.431f, 0.271f, 0.141f);

            Color brownRed = Color(0.455f, 0.255f, 0.165f);

            this->_addColors(
                0.0f, amber, brown, brownRed
            );

            Color darkYellow = Color(0.169f, 0.118f, 0.055f);

            Color dark = Color(0.133f, 0.075f, 0.043f);

            Color darkRed = Color(0.157f, 0.063f, 0.043f);

            this->_addColors(
                1.0f, darkYellow, dark, darkRed
            );
        }
};
