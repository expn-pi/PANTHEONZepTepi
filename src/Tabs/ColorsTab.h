#pragma once

#include <memory>
#include <string>

#include "../Components/Title.h"
#include "../Components/Slider.h"
#include "../Components/InterpolationTab.h"
#include "../Components/InterpolationGroup.h"

class ColorsTab : public InterpolationTab
{
    public:

        ColorsTab(int x, int y, std::string name) :
            InterpolationTab(x, y, name)
        {
            this->_addSkinColor();
            this->_addEyesColor();
            this->_addHairColor();
        }

    private:

        // Groups

        void _addSkinColor()
        {
            Title title = Title(20, 290, "Pele");

            std::shared_ptr<Slider> melanin =
                std::make_shared<Slider>(
                    40, 250, "Melanina", "Melanin"
                );

            std::shared_ptr<Slider> hue =
                std::make_shared<Slider>(
                    80, 200, "Matiz", "Hue"
                );

            InterpolationGroup skinColor =
                InterpolationGroup("SkinColor");

            skinColor.SetTitle(title);

            skinColor.AddComponent(melanin);
            skinColor.AddComponent(hue);

            this->_addGroup(skinColor);
        }

        void _addEyesColor()
        {
            Title title = Title(420, 350, "Olhos");

            std::shared_ptr<Slider> melanin =
                std::make_shared<Slider>(
                    440, 310, "Melanina", "Melanin"
                );

            std::shared_ptr<Slider> hue =
                std::make_shared<Slider>(
                    480, 260, "Matiz", "Hue"
                );

            InterpolationGroup eyesColor =
                InterpolationGroup("EyeColor");

            eyesColor.SetTitle(title);

            eyesColor.AddComponent(melanin);
            eyesColor.AddComponent(hue);

            this->_addGroup(eyesColor);
        }

        void _addHairColor()
        {
            Title title = Title(420, 190, "Cabelos");

            std::shared_ptr<Slider> melanin =
                std::make_shared<Slider>(
                    440, 150, "Melanina", "Melanin"
                );

            std::shared_ptr<Slider> hue =
                std::make_shared<Slider>(
                    480, 100, "Matiz", "Hue"
                );

            InterpolationGroup hairColor =
                InterpolationGroup("HairColor");

            hairColor.SetTitle(title);

            hairColor.AddComponent(melanin);
            hairColor.AddComponent(hue);

            this->_addGroup(hairColor);
        }
};
