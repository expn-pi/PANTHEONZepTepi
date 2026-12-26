#pragma once

#include <list>
#include <string>

class InterpolationCommand
{
    private:

        std::list<std::string> _notationPath;

        float _value;

    public:

        InterpolationCommand(
            std::list<std::string> notationPath,
            float value
        )
        {
            this->_notationPath = notationPath;

            this->_value = value;
        }

        // Path

        void AddFirstName(std::string name)
        {
            this->_notationPath.push_front(name);
        }

        void RemoveFirstName()
        {
            this->_notationPath.pop_front();
        }

        // Get

        std::string GetFirstName()
        {
            return this->_notationPath.front();
        }

        std::list<std::string> GetNotationPath()
        {
            return this->_notationPath;
        }

        float GetValue()
        {
            return this->_value;
        }
};
