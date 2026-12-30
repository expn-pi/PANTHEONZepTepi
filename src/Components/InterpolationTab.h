#pragma once

#include <string>
#include <vector>
#include <optional>

#include "Tab.h"
#include "InterpolationGroup.h"

class InterpolationTab : public Tab
{
    private:

        std::vector<InterpolationGroup> _groups;

    public:

        InterpolationTab(int x, int y, std::string name) :
            Tab(x, y, name)
        {
        }

        // Set

        void SetInterpolation(
            InterpolationCommand command
        ) override
        {
            for (InterpolationGroup& group : this->_groups)
            {
                group.SetInterpolation(command);
            }
        }

        // Run

        std::optional<InterpolationCommand>
            Run(MouseManager mouse) override
        {
            std::optional<InterpolationCommand> command;

            for (InterpolationGroup& group : this->_groups)
            {
                std::optional<InterpolationCommand>
                    groupCommand = group.Run(mouse);

                bool isChanged = groupCommand.has_value();

                if (isChanged)
                {
                    command = groupCommand;
                }
            }

            return command;
        }

    protected:

        void _addGroup(InterpolationGroup group)
        {
            this->_groups.push_back(group);
        }
};
