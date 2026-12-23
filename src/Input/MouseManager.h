#pragma once

 
class MouseManager
{
    private:
        
        bool _isLeftClicked;
    
        float _position[2];
        float _lastPosition[2];
    
    public:
        
        MouseManager()
        {
            this->_isLeftClicked = false;
            
            for (int i = 0; i < 2; i++)
            {
                this->_position[i] = 0.0f;
                
                this->_lastPosition[i] = 0.0f;
            }
        }
    
        // Set
    
        void SetIsLeftClicked(bool isLeftClicked)
        {
            this->_isLeftClicked = isLeftClicked;
        }
    
        void UpdatePosition(int x, int y)
        {
            for (int i=0; i<2; i++)
            {
                float coordinate = this->_position[i];
                
                this->_lastPosition[i] = coordinate;
            }
            
            float f_x = (float)x;
            float f_y = (float)y;
            
            this->_position[0] = f_x;
            this->_position[1] = f_y;
        }
    
        // Get
    
        bool GetIsLeftClicked()
        {
            return this->_isLeftClicked;
        }
    
        float* GetPosition()
        {
            return this->_position;
        }
};