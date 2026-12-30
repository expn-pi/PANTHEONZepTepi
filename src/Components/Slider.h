#pragma once

#include <string>
#include <vector>
#include <algorithm>

#include <GL/glut.h>

#include "../Drawing/Vertex.h"
#include "../Auxiliary/AuxDraw.h"
#include "AbstractInterpolationComponent.h"

class Slider : public AbstractInterpolationComponent
{
    private:

        int _x;
        int _y;

        int _d_x = 100;
        int _d_y = 7;

        std::string _text;

        // From -1 to 1

        float _value;

        float _center_x;
        float _half_d_x;

        float _button_x;

        int _button_half_d_x = 10;

    public:

        Slider(
            int x, int y, std::string text,
            std::string notationName = ""
        ) :
            AbstractInterpolationComponent(notationName)
        {
            this->_x = x;
            this->_y = y;

            this->_text = text;

            this->_half_d_x = (float)this->_d_x / 2.0f;

            this->_center_x = (float)x + this->_half_d_x;

            this->SetValue(0.0f);
        }

        // Set

        void SetValue(float value) override
        {
            this->_value = value;

            float distance = value * this->_half_d_x;

            this->_button_x = this->_center_x + distance;
        }

        // Get

        float GetValue() override
        {
            return this->_value;
        }

    private:

        // Click

        void _updateValue(MouseManager mouse) override
        {
            // The area has the whole button, even at the ends

            int button_d_x = 2 * this->_button_half_d_x;

            int area_x = this->_x - this->_button_half_d_x;
            int area_y = this->_y - this->_d_y;

            int area_d_x = this->_d_x + button_d_x;
            int area_d_y = 2 * this->_d_y;

            bool isClicked =
                BaseComponent::
                    IsClicked(
                        area_x, area_y,
                        area_d_x, area_d_y, mouse
                    );

            if (isClicked)
            {
                float* position = mouse.GetPosition();

                float mouse_x = position[0];

                float distance = mouse_x - this->_center_x;

                float value = distance / this->_half_d_x;

                float clampedValue =
                    std::clamp(
                        value, -1.0f, 1.0f
                    );

                this->SetValue(clampedValue);
            }
        }

        // Draw

        void _draw() override
        {
            AuxDraw::DrawEllipse(this->_x, this->_y);

            int text_y = this->_y + 10;

            const char* text = this->_text.c_str();

            glColor3f(0.0f, 0.0f, 0.0f);

            AuxDraw::DrawText(this->_x, text_y, 20, text);

            this->_drawBar();

            this->_drawButton();
        }

        void _drawBar()
        {
            float d_x = (float)this->_d_x;
            float d_y = (float)this->_d_y;

            float x_0 = (float)this->_x;
            float y_1 = (float)this->_y;

            float x_1 = x_0 + d_x;
            float y_0 = y_1 - d_y;

            float button_x = this->_button_x;

            this->_drawRectangle(x_0, y_0, x_1, y_1, 0.3f);

            this->_drawRectangle(
                x_0, y_0, button_x, y_1, 0.7f
            );
        }

        void _drawButton()
        {
            float half_d_x = (float)this->_button_half_d_x;

            float x_0 = this->_button_x - half_d_x;
            float x_1 = this->_button_x + half_d_x;

            float y = (float)this->_y;

            float y_0 = y - 9.0f;
            float y_1 = y + 3.0f;

            this->_drawRectangle(x_0, y_0, x_1, y_1, 0.7f);
        }

        void _drawRectangle(
            float x_0, float y_0,
            float x_1, float y_1, float gray
        )
        {
            std::vector<Vertex> vertices =
            {
                Vertex(x_0, y_1), Vertex(x_1, y_1),
                Vertex(x_1, y_0), Vertex(x_0, y_0)
            };

            glColor3f(gray, gray, gray);

            AuxDraw::DrawPolygon(GL_POLYGON, vertices);

            glColor3f(0.0f, 0.0f, 0.0f);

            AuxDraw::DrawPolygon(GL_LINE_LOOP, vertices);
        }
};
