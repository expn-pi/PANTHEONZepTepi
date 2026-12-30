#pragma once

#include <cfloat>
#include <vector>

#include "../Drawing/Color.h"

class ColorInterpolator
{
    private:

        // From -1 to 1, in ascending order

        std::vector<float> _melanins;

        // For each melanin, the colors of the hues -1, 0 and 1

        std::vector<std::vector<Color>> _colors;

    public:

        // Get

        Color GetColor(float melanin, float hue)
        {
            size_t index_0 = this->_getIntervalIndex(melanin);
            size_t index_1 = index_0 + 1;

            float melanin_0 = this->_melanins[index_0];
            float melanin_1 = this->_melanins[index_1];

            float distance = melanin - melanin_0;
            float interval = melanin_1 - melanin_0;

            float weight_1 = distance / interval;

            Color color_0 = this->_getColorByHue(index_0, hue);
            Color color_1 = this->_getColorByHue(index_1, hue);
 
            return
                Color::BlendColors(weight_1, color_0, color_1);
        }

        // The melanin and the hue of the closest color

        std::vector<float> GetClosestValues(Color color)
        {
            std::vector<float> closestValues;

            float closestDistance = FLT_MAX;

            for (int i = 0; i <= 100; i++)
            {
                float melanin = this->_getSearchValue(i);

                for (int j = 0; j <= 100; j++)
                {
                    float hue = this->_getSearchValue(j);

                    Color otherColor =
                        this->GetColor(melanin, hue);

                    float distance =
                        color.GetSquaredDistance(otherColor);

                    bool isCloser = distance < closestDistance;

                    if (isCloser)
                    {
                        closestDistance = distance;

                        closestValues = { melanin, hue };
                    }
                }
            }

            return closestValues;
        }

    protected:

        // The colors of the hues -1, 0 and 1

        void _addColors(
            float melanin,
            Color color_0, Color color_1, Color color_2
        )
        {
            std::vector<Color> colors =
                { color_0, color_1, color_2 };

            this->_melanins.push_back(melanin);

            this->_colors.push_back(colors);
        }

    private:

        size_t _getIntervalIndex(float melanin)
        {
            size_t lastIndex = this->_melanins.size() - 2;

            for (size_t i = 0; i < lastIndex; i++)
            {
                float nextMelanin = this->_melanins[i + 1];

                bool isInInterval = melanin < nextMelanin;

                if (isInInterval)
                {
                    return i;
                }
            }

            return lastIndex;
        }

        Color _getColorByHue(size_t index, float hue)
        {
            std::vector<Color>& colors = this->_colors[index];

            Color middleColor = colors[1];

            bool isNegative = hue < 0.0f;

            if (isNegative)
            {
                Color firstColor = colors[0];

                float weight = 1.0f + hue;

                return
                    Color::BlendColors(
                        weight, firstColor, middleColor
                    );
            }
            else
            {
                Color lastColor = colors[2];

                return
                    Color::BlendColors(
                        hue, middleColor, lastColor
                    );
            }
        }

        // From the center to the extremes (0, -0.02, 0.02,
        // -0.04...), so that a tie keeps the most neutral value

        float _getSearchValue(int index)
        {
            int distance = (index + 1) / 2;

            float value = (float)distance / 50.0f;

            bool isOdd = index % 2 == 1;

            if (isOdd)
            {
                return -value;
            }
            else
            {
                return value;
            }
        }
};
