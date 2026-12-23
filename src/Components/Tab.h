#pragma once

#include <string>

#include <GL/glut.h>

#include "BaseComponent.h"
#include "../Auxiliary/AuxDraw.h"

class Tab : public BaseComponent
{
    private:

        int _x;
        int _y;
    
        int _d_x = 100;
        int _d_y = 20;

        std::string _name;

    public:

        Tab(int x, int y, std::string name)
        {
            this->_x = x;
            this->_y = y;

            this->_name = name;
        }

        // Get

        std::string GetName()
        {
            return this->_name;
        }

        bool GetIsClicked(MouseManager mouse)
        {
            return
                BaseComponent::
                    IsClicked(
                        this->_x, this->_y, _d_x, _d_y, mouse
                    );
        }

        // Draw

        void Draw(bool isCurrent)
        {
            if (isCurrent)
            {
                glColor3f(0.0f, 0.0f, 0.0f);
            }
            else
            {
                glColor3f(0.55f, 0.55f, 0.55f);
            }

            int text_x = this->_x + 5;
            int text_y = this->_y + 5;

            const char* text = this->_name.c_str();

            AuxDraw::DrawText(text_x, text_y, 20, text);
        }
};
