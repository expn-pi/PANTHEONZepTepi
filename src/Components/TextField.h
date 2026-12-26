#pragma once

#include <string>
#include <vector>

#include <GL/glut.h>

#include "BaseComponent.h"
#include "../Drawing/Vertex.h"
#include "../Auxiliary/AuxDraw.h"

class TextField : public BaseComponent
{
    private:

        int _x;
        int _y;

        int _d_x = 180;
        int _d_y = 50;

        size_t _maxLength = 12;

        std::string _text;

    public:

        TextField(int x, int y)
        {
            this->_x = x;
            this->_y = y;
        }

        // Get

        std::string GetText()
        {
            return this->_text;
        }

        // Keyboard

        void UpdateText(unsigned char key)
        {
            bool isBackspace = key == '\b';

            if (isBackspace)
            {
                this->_removeLastLetter();
            }
            else
            {
                this->_addLetter(key);
            }
        }

        // Draw

        void Draw()
        {
            this->_drawBox();

            int text_x = this->_x + 10;
            int text_y = this->_y + 20;

            const char* text = this->_text.c_str();

            AuxDraw::DrawText(text_x, text_y, 20, text);
        }

    private:

        // Keyboard

        void _addLetter(unsigned char key)
        {
            size_t length = this->_text.length();

            bool isNotFull = length < this->_maxLength;

            if (isNotFull)
            {
                char letter = (char)key;

                this->_text.push_back(letter);
            }
        }

        void _removeLastLetter()
        {
            bool isNotEmpty = !this->_text.empty();

            if (isNotEmpty)
            {
                this->_text.pop_back();
            }
        }

        // Draw

        void _drawBox()
        {
            float d_x = (float)this->_d_x;
            float d_y = (float)this->_d_y;

            float x_0 = (float)this->_x;
            float y_0 = (float)this->_y;

            float x_1 = x_0 + d_x;
            float y_1 = y_0 + d_y;

            std::vector<Vertex> vertices =
            {
                Vertex(x_0, y_0), Vertex(x_0, y_1),
                Vertex(x_1, y_1), Vertex(x_1, y_0)
            };

            glColor3f(1.0f, 1.0f, 1.0f);

            AuxDraw::DrawPolygon(GL_POLYGON, vertices);

            glColor3f(0.0f, 0.0f, 0.0f);

            AuxDraw::DrawPolygon(GL_LINE_LOOP, vertices);
        }
};
