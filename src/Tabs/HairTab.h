#pragma once

#include <memory>
#include <string>

#include "../Components/Slider.h"
#include "../Components/Toggle.h"
#include "../Components/InterpolationTab.h"
#include "../Components/InterpolationGroup.h"

class HairTab : public InterpolationTab
{
    public:

        HairTab(int x, int y, std::string name) :
            InterpolationTab(x, y, name)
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

            InterpolationGroup hairShape =
                InterpolationGroup("HairShape");

            hairShape.AddComponent(size);
            hairShape.AddComponent(curlyness);
            hairShape.AddComponent(baldness);

            this->_addGroup(hairShape);
        }
};
