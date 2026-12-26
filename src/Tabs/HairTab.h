#pragma once

#include <memory>
#include <string>
#include <vector>
#include <optional>

#include "../Components/Tab.h"
#include "../Components/Slider.h"
#include "../Components/Toggle.h"

class HairTab : public Tab
{
    private:

        std::string _notationName = "HairShape";

        std::vector<
            std::shared_ptr<AbstractInterpolationComponent>
        >
            _components;

    public:

        HairTab(int x, int y, std::string name) :
            Tab(x, y, name)
        {
            std::shared_ptr<Slider> size =
                std::make_shared<Slider>(
                    40, 250, "Cabelo", "Size"
                );

            std::shared_ptr<Slider> curlyness =
                std::make_shared<Slider>(
                    80, 200, "Ondulacao", "Curlyness"
                );

            std::shared_ptr<Toggle> baldness =
                std::make_shared<Toggle>(
                    480, 220, "Careca", false, "Baldness"
                );

            this->_components = { size, curlyness, baldness };
        }

        // Set

        void SetInterpolation(
            InterpolationCommand command
        ) override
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
            Run(MouseManager mouse) override
        {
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
