#pragma once

#include <vector>

#include <GL/glut.h>

class Color
{
    private:

        // Red, green, blue and alpha

        float _channels[4];

    public:

        // Constructors

        Color() : Color(0.0f, 0.0f, 0.0f){}

        Color(float r, float g, float b) : Color(r, g, b, 1.0f){}

        Color(float r, float g, float b, float a)
        {
            this->_channels[0] = r;
            this->_channels[1] = g;
            this->_channels[2] = b;
            this->_channels[3] = a;
        }

        // Static

        static Color BlendColors(
            float weight_1, Color color_0, Color color_1
        )
        {
            float weight_0 = 1.0f - weight_1;

            Color colorToAdd_0 =
                Color::GetMultipliedColor(weight_0, color_0);

            Color colorToAdd_1 =
                Color::GetMultipliedColor(weight_1, color_1);

            Color outputColor =
                Color(0.0f, 0.0f, 0.0f, 0.0f);

            outputColor.AddColor(colorToAdd_0);
            outputColor.AddColor(colorToAdd_1);

            return outputColor;
        }

        static Color GetBalancedColor(
            std::vector<int> quantities,
            std::vector<Color> colors
        )
        {
            float quantitiesSum = 0.0f;

            Color colorsSum = Color(0.0f, 0.0f, 0.0f, 0.0f);

            size_t colorsSize = colors.size();

            for (size_t i = 0; i < colorsSize; i++)
            {
                float quantity = (float)quantities[i];

                Color color = colors[i];

                Color multipliedColor =
                    Color::GetMultipliedColor(quantity, color);

                colorsSum.AddColor(multipliedColor);

                quantitiesSum += quantity;
            }

            float inverseSum = 1.0f / quantitiesSum;

            return
                Color::GetMultipliedColor(inverseSum, colorsSum);
        }

        static Color GetMultipliedColor(
            float multiplier, Color color
        )
        {
            Color outputColor = Color();

            for (int i = 0; i < 4; i++)
            {
                float channel = color.GetChannel(i);

                float outputChannel = multiplier * channel;

                outputColor._channels[i] = outputChannel;
            }

            return outputColor;
        }

        // Local

        float GetChannel(int index)
        {
            return this->_channels[index];
        }

        // Without the square root, because it is only compared

        float GetSquaredDistance(Color color)
        {
            float squaredDistance = 0.0f;

            for (int i = 0; i < 3; i++)
            {
                float channel = this->_channels[i];

                float otherChannel = color.GetChannel(i);

                float difference = channel - otherChannel;

                float square = difference * difference;

                squaredDistance += square;
            }

            return squaredDistance;
        }

        void AddColor(Color color)
        {
            for (int i = 0; i < 4; i++)
            {
                float channel = this->_channels[i];

                float channelToAdd = color.GetChannel(i);

                float newChannel = channel + channelToAdd;

                this->_channels[i] = newChannel;
            }
        }

        void Activate()
        {
            float r = this->_channels[0];
            float g = this->_channels[1];
            float b = this->_channels[2];
            float a = this->_channels[3];

            glColor4f(r, g, b, a);
        }
};
