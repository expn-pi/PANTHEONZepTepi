#pragma once

#include <memory>
#include <string>

#include "../Components/Slider.h"
#include "../Components/Toggle.h"
#include "../Components/InterpolationTab.h"
#include "../Components/InterpolationGroup.h"

class BodyTab : public InterpolationTab
{
    public:

        BodyTab(int x, int y, std::string name) :
            InterpolationTab(x, y, name)
        {
            this->_addBodyShape();
            this->_addMuscles();
            this->_addFat();
        }

    private:

        // Groups

        void _addBodyShape()
        {
            std::shared_ptr<Toggle> gender =
                std::make_shared<Toggle>(
                    100, 275, "Genero", false, "Gender"
                );

            std::shared_ptr<Slider> height =
                std::make_shared<Slider>(
                    45, 200, "Altura", "Height"
                );

            std::shared_ptr<Slider> breasts =
                std::make_shared<Slider>(
                    100, 100, "Seios", "Breasts"
                );

            InterpolationGroup bodyShape =
                InterpolationGroup("BodyShape");

            bodyShape.AddComponent(gender);
            bodyShape.AddComponent(height);
            bodyShape.AddComponent(breasts);

            this->_addGroup(bodyShape);
        }

        void _addMuscles()
        {
            std::shared_ptr<Slider> overall =
                std::make_shared<Slider>(
                    440, 350, "Musculos", "Overall"
                );

            std::shared_ptr<Slider> trunk =
                std::make_shared<Slider>(
                    480, 300, "M-Tronco", "Trunk"
                );

            std::shared_ptr<Slider> legs =
                std::make_shared<Slider>(
                    480, 250, "M-Pernas", "Legs"
                );

            InterpolationGroup muscles =
                InterpolationGroup("Muscles");

            muscles.AddComponent(overall);
            muscles.AddComponent(trunk);
            muscles.AddComponent(legs);

            this->_addGroup(muscles);
        }

        void _addFat()
        {
            std::shared_ptr<Slider> overall =
                std::make_shared<Slider>(
                    440, 150, "Gordura", "Overall"
                );

            std::shared_ptr<Slider> trunk =
                std::make_shared<Slider>(
                    480, 100, "G-Tronco", "Trunk"
                );

            std::shared_ptr<Slider> legs =
                std::make_shared<Slider>(
                    480, 50, "G-Pernas", "Legs"
                );

            InterpolationGroup fat =
                InterpolationGroup("Fat");

            fat.AddComponent(overall);
            fat.AddComponent(trunk);
            fat.AddComponent(legs);

            this->_addGroup(fat);
        }
};
