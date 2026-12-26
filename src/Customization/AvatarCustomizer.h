#pragma once

#include <map>
#include <list>
#include <string>
#include <vector>

#include "InterpolationCommand.h"

class AvatarCustomizer
{
    private:

        std::map<std::list<std::string>, float*> _values;

    public:

        AvatarCustomizer(
            std::map<std::list<std::string>, float*> values
        )
        {
            this->_values = values;
        }

        // Set

        void SetInterpolation(InterpolationCommand command)
        {
            std::list<std::string> notationPath =
                command.GetNotationPath();

            // An unknown path stops the program here

            float* value = this->_values.at(notationPath);

            *value = command.GetValue();
        }

        // Get

        std::vector<InterpolationCommand> GetInterpolations()
        {
            std::vector<InterpolationCommand> commands;

            for (
                std::pair<const std::list<std::string>, float*>
                    pathValue : this->_values
            )
            {
                std::list<std::string> notationPath =
                    pathValue.first;

                float* value = pathValue.second;

                InterpolationCommand command =
                    InterpolationCommand(notationPath, *value);

                commands.push_back(command);
            }

            return commands;
        }
};
