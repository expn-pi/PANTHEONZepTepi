#pragma once

#include <memory>
#include <string>
#include <vector>
#include <optional>

#include "Title.h"
#include "AbstractInterpolationComponent.h"

class InterpolationGroup
{
    private:

        std::string _notationName;

        std::optional<Title> _title;

        std::vector<
            std::shared_ptr<AbstractInterpolationComponent>
        >
            _components;

    public:

        InterpolationGroup(std::string notationName)
        {
            this->_notationName = notationName;
        }

        // Add

        void AddComponent(
            std::shared_ptr<AbstractInterpolationComponent>
                component
        )
        {
            this->_components.push_back(component);
        }

        // Set

        void SetTitle(Title title)
        {
            this->_title = title;
        }

        void SetInterpolation(InterpolationCommand command)
        {
            std::string firstName = command.GetFirstName();

            bool isSameName = firstName == this->_notationName;

            if (isSameName)
            {
                command.RemoveFirstName();

                this->_setComponents(command);
            }
        }

        // Run

        std::optional<InterpolationCommand>
            Run(MouseManager mouse)
        {
            this->_drawTitle();

            std::optional<InterpolationCommand> command;

            for (
                std::shared_ptr<AbstractInterpolationComponent>
                    component : this->_components
            )
            {
                std::optional<InterpolationCommand>
                    componentCommand =
                        component->Run(mouse);

                bool isChanged = componentCommand.has_value();

                if (isChanged)
                {
                    componentCommand->
                        AddFirstName(this->_notationName);

                    command = componentCommand;
                }
            }

            return command;
        }

    private:

        void _drawTitle()
        {
            bool isTitled = this->_title.has_value();

            if (isTitled)
            {
                this->_title->Draw();
            }
        }

        void _setComponents(InterpolationCommand command)
        {
            for (
                std::shared_ptr<AbstractInterpolationComponent>
                    component : this->_components
            )
            {
                component->SetInterpolation(command);
            }
        }
};
