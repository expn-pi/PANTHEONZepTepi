#pragma once

#include "../Input/MouseManager.h"

class BaseComponent
{
    public:
    
        static bool IsClicked(
                int x, int y, int d_x, int d_y, MouseManager mouse
            )
        {
            bool isClick = mouse.GetIsLeftClicked();
	        
            if (isClick)
            {
                float* position = mouse.GetPosition();
                    
                float mouse_x = position[0];
                float mouse_y = position[1];
                    
                // Hit limits
                int x_0 = x;
                int y_0 = y;
                int x_1 = x + d_x;
                int y_1 = y + d_y;
                    
                return
                    BaseComponent::
                        _isInArea(
                            mouse_x, mouse_y, x_0, y_0, x_1, y_1
                        );
            }
            else
            {
                return false;
            }
        }
    
    protected:
    
        static bool _isInArea(
            float mouse_x, float mouse_y,
            int x_0, int y_0, int x_1, int y_1
        )
        {
            bool isGreaterThan_x_0 = mouse_x > x_0;
	    
            if (isGreaterThan_x_0)
            {
                bool isGreaterThan_y_0 = mouse_y > y_0;
		    
                if (isGreaterThan_y_0)
                {
                    bool isLowerThan_x_1 = mouse_x < x_1;
			    
                    if (isLowerThan_x_1)
                    {
                        return mouse_y < y_1;	
                    }
                    else
                    {
                        return false;	
                    }
                }
                else
                {
                    return false;	
                }
            }
            else
            {
                return false;	
            }
        }
};