#pragma once

#include <list>
#include <string>
#include <optional>

#include "BaseComponent.h"
#include "../Customization/InterpolationCommand.h"

class AbstractInterpolationComponent : public BaseComponent
{
    private:

        std::string _notationName;

    public:

        AbstractInterpolationComponent(
            std::string notationName
        )
        {
            this->_notationName = notationName;
        }

        // Set

        virtual void SetValue(float value) = 0;

        void SetInterpolation(InterpolationCommand command)
        {
            std::string firstName = command.GetFirstName();

            bool isSameName = firstName == this->_notationName;

            if (isSameName)
            {
                float value = command.GetValue();

                this->SetValue(value);
            }
        }

        // Get

        virtual float GetValue() = 0;

        // Run

        std::optional<InterpolationCommand> Run(
            MouseManager mouse
        )
        {
            float lastValue = this->GetValue();

            this->_updateValue(mouse);

            this->_draw();

            float value = this->GetValue();

            bool isChanged = value != lastValue;

            if (isChanged)
            {
                std::list<std::string> notationPath =
                    { this->_notationName };

                return InterpolationCommand(notationPath, value);
            }
            else
            {
                return std::nullopt;
            }
        }

    protected:

        virtual void _updateValue(MouseManager mouse) = 0;

        virtual void _draw() = 0;
};
