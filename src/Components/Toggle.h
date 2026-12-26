#pragma once

#include <string>
#include <vector>

#include <GL/glut.h>

#include "../Drawing/Vertex.h"
#include "../Auxiliary/AuxDraw.h"
#include "AbstractInterpolationComponent.h"

class Toggle : public AbstractInterpolationComponent
{
    private:

        int _x;
        int _y;

        // Distance from _x to each square

        int _on_x = 20;
        int _off_x = 60;

        int _squareSize = 20;

        std::string _text;

        bool _isOn;

    public:

        Toggle(
            int x, int y, std::string text, bool isOn,
            std::string notationName = ""
        ) :
            AbstractInterpolationComponent(notationName)
        {
            this->_x = x;
            this->_y = y;

            this->_text = text;

            this->_isOn = isOn;
        }

        // Set

        void SetIsOn(bool isOn)
        {
            this->_isOn = isOn;
        }

        void SetValue(float value) override
        {
            this->_isOn = value > 0.0f;
        }

        // Get

        bool GetIsOn()
        {
            return this->_isOn;
        }

        float GetValue() override
        {
            if (this->_isOn)
            {
                return 1.0f;
            }
            else
            {
                return 0.0f;
            }
        }

    private:

        // Click

        void _updateValue(MouseManager mouse) override
        {
            bool isOnClicked =
                this->_getIsSquareClicked(this->_on_x, mouse);

            if (isOnClicked)
            {
                this->_isOn = true;
            }

            bool isOffClicked =
                this->_getIsSquareClicked(this->_off_x, mouse);

            if (isOffClicked)
            {
                this->_isOn = false;
            }
        }

        bool _getIsSquareClicked(int d_x, MouseManager mouse)
        {
            int square_x = this->_x + d_x;
            int square_y = this->_y + 10;

            return
                BaseComponent::
                    IsClicked(
                        square_x, square_y, this->_squareSize,
                        this->_squareSize, mouse
                    );
        }

        // Draw

        void _draw() override
        {
            int ellipse_y = this->_y + 27;

            AuxDraw::DrawEllipse(this->_x, ellipse_y);

            int text_x = this->_x + 10;
            int text_y = this->_y + 40;

            const char* text = this->_text.c_str();

            glColor3f(0.0f, 0.0f, 0.0f);

            AuxDraw::DrawText(text_x, text_y, 20, text);

            bool isOff = !this->_isOn;

            this->_drawSquare(this->_on_x, this->_isOn);

            this->_drawSquare(this->_off_x, isOff);
        }

        void _drawSquare(int d_x, bool isMarked)
        {
            float size = (float)this->_squareSize;

            float x_0 = (float)(this->_x + d_x);
            float y_0 = (float)(this->_y + 12);

            float x_1 = x_0 + size;
            float y_1 = y_0 + size;

            std::vector<Vertex> vertices =
            {
                Vertex(x_0, y_0), Vertex(x_0, y_1),
                Vertex(x_1, y_1), Vertex(x_1, y_0)
            };

            if (isMarked)
            {
                glColor3f(0.3f, 0.3f, 0.3f);
            }
            else
            {
                glColor3f(0.8f, 0.8f, 0.8f);
            }

            AuxDraw::DrawPolygon(GL_POLYGON, vertices);

            glColor3f(0.0f, 0.0f, 0.0f);

            AuxDraw::DrawPolygon(GL_LINE_LOOP, vertices);
        }
};
