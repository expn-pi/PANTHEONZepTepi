#pragma once

#include "ColorInterpolator.h"

// The colors were adapted from PANTHEON's notation, because the
// drawings of this program have no light

class SkinColorInterpolator : public ColorInterpolator
{
    public:

        SkinColorInterpolator()
        {
            Color lightOlive = Color(0.945f, 0.882f, 0.761f);

            Color light = Color(0.973f, 0.871f, 0.792f);

            Color lightRed = Color(0.973f, 0.82f, 0.788f);

            this->_addColors(-1.0f, lightOlive, light, lightRed);

            Color mediumOlive = Color(0.667f, 0.576f, 0.4f);

            Color medium = Color(0.69f, 0.537f, 0.404f);

            Color mediumRed = Color(0.698f, 0.482f, 0.42f);

            this->_addColors(0.0f, mediumOlive, medium, mediumRed);

            Color darkOlive = Color(0.188f, 0.141f, 0.075f);

            Color dark = Color(0.2f, 0.102f, 0.063f);

            Color darkRed = Color(0.204f, 0.094f, 0.067f);

            this->_addColors(1.0f, darkOlive, dark, darkRed);
        }
};
