#pragma once

#include <memory>
#include <string>

#include "../Components/Toggle.h"
#include "../Components/InterpolationTab.h"
#include "../Components/InterpolationGroup.h"

class ClothesTab : public InterpolationTab
{
    public:

        ClothesTab(int x, int y, std::string name) :
            InterpolationTab(x, y, name)
        {
            std::shared_ptr<Toggle> nakedness =
                std::make_shared<Toggle>(
                    100, 275, "Pelado(a)", true, "Nakedness"
                );

            InterpolationGroup clothes =
                InterpolationGroup("Clothes");

            clothes.AddComponent(nakedness);

            this->_addGroup(clothes);
        }
};
