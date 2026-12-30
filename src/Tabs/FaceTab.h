#pragma once

#include <memory>
#include <string>

#include "../Components/Slider.h"
#include "../Components/InterpolationTab.h"
#include "../Components/InterpolationGroup.h"

class FaceTab : public InterpolationTab
{
    public:

        FaceTab(int x, int y, std::string name) :
            InterpolationTab(x, y, name)
        {
            this->_addFaceShape();
            this->_addFat();
            this->_addMouth();
            this->_addEyes();
            this->_addNose();
        }

    private:

        // Groups

        void _addFaceShape()
        {
            std::shared_ptr<Slider> chin =
                std::make_shared<Slider>(
                    60, 300, "Queixo", "Chin"
                );

            InterpolationGroup faceShape =
                InterpolationGroup("FaceShape");

            faceShape.AddComponent(chin);

            this->_addGroup(faceShape);
        }

        void _addFat()
        {
            std::shared_ptr<Slider> face =
                std::make_shared<Slider>(
                    100, 250, "Gordura", "Face"
                );

            InterpolationGroup fat =
                InterpolationGroup("Fat");

            fat.AddComponent(face);

            this->_addGroup(fat);
        }

        void _addMouth()
        {
            std::shared_ptr<Slider> size =
                std::make_shared<Slider>(
                    60, 150, "Boca", "Size"
                );

            std::shared_ptr<Slider> width =
                std::make_shared<Slider>(
                    100, 100, "Largura", "Width"
                );

            InterpolationGroup mouth =
                InterpolationGroup("Mouth");

            mouth.AddComponent(size);
            mouth.AddComponent(width);

            this->_addGroup(mouth);
        }

        void _addEyes()
        {
            std::shared_ptr<Slider> size =
                std::make_shared<Slider>(
                    440, 300, "Olhos", "Size"
                );

            std::shared_ptr<Slider> inclination =
                std::make_shared<Slider>(
                    480, 250, "Inclinacao", "Inclination"
                );

            InterpolationGroup eyes =
                InterpolationGroup("Eyes");

            eyes.AddComponent(size);
            eyes.AddComponent(inclination);

            this->_addGroup(eyes);
        }

        void _addNose()
        {
            std::shared_ptr<Slider> size =
                std::make_shared<Slider>(
                    440, 175, "Nariz", "Size"
                );

            std::shared_ptr<Slider> width =
                std::make_shared<Slider>(
                    480, 125, "Largura", "Width"
                );

            std::shared_ptr<Slider> inclination =
                std::make_shared<Slider>(
                    480, 75, "Inclinacao", "Inclination"
                );

            InterpolationGroup nose =
                InterpolationGroup("Nose");

            nose.AddComponent(size);
            nose.AddComponent(width);
            nose.AddComponent(inclination);

            this->_addGroup(nose);
        }
};
