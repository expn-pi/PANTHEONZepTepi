#pragma once

#include <string>

#include <GL/glut.h>

#include "../Auxiliary/AuxDraw.h"

class Title
{
    private:

        int _x;
        int _y;
    
        int _text_x;
        int _text_y;

        std::string _text;

    public:

        Title(int x, int y, std::string text)
        {
            this->_x = x;
            this->_y = y;
            
            this->_text_x = this->_x + 7;
            this->_text_y = this->_y + 7;

            this->_text = text;
        }

        // Draw

        void Draw()
        {
            AuxDraw::DrawEllipse(this->_x, this->_y);

            const char* text = this->_text.c_str();

            glColor3f(0.0f, 0.0f, 0.0f);

            AuxDraw::
                DrawText(this->_text_x, this->_text_y, 20, text);
        }
};
