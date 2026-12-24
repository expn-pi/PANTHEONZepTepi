#pragma once

#include <string>

#include <GL/glut.h>

#include "BaseComponent.h"
#include "../Auxiliary/AuxDraw.h"

class Button : public BaseComponent
{
    private:

        int _x;
        int _y;

        int _d_x = 100;
        int _d_y = 50;

        std::string _text;

    public:

        Button(int x, int y, std::string text)
        {
            this->_x = x;
            this->_y = y;

            this->_text = text;
        }

        // Get

        bool GetIsClicked(MouseManager mouse)
        {
            return
                BaseComponent::
                    IsClicked(
                        this->_x, this->_y,
                        this->_d_x, this->_d_y, mouse
                    );
        }

        // Draw

        void Draw()
        {
            int ellipse_y = this->_y + 20;

            AuxDraw::DrawEllipse(this->_x, ellipse_y);

            int text_x = this->_x + 10;
            int text_y = this->_y + 20;

            const char* text = this->_text.c_str();

            glColor3f(0.0f, 0.0f, 0.0f);

            AuxDraw::DrawText(text_x, text_y, 20, text);
        }
};
