#pragma once

#include <map>
#include <list>
#include <string>
#include <vector>

#include "Morfo.h"
#include "InterpolationCommand.h"

class Avatar
{
    private:

        Morfo _morfo;

    public:

        Avatar()
        {
            // All the values start at 0, except the nakedness

            this->_morfo = Morfo();

            this->_morfo.Pelado = 1.0f;
        }

        // Set

        void SetMorfo(Morfo morfo)
        {
            this->_morfo = morfo;
        }

        void SetInterpolation(InterpolationCommand command)
        {
            std::map<std::list<std::string>, float*> values =
                this->_getValues();

            std::list<std::string> notationPath =
                command.GetNotationPath();

            // An unknown path stops the program here

            float* value = values.at(notationPath);

            *value = command.GetValue();
        }

        // Get

        Morfo GetMorfo()
        {
            return this->_morfo;
        }

        std::vector<InterpolationCommand>
            GetInterpolations()
        {
            std::map<std::list<std::string>, float*> values =
                this->_getValues();

            std::vector<InterpolationCommand> commands;

            for (
                std::pair<const std::list<std::string>, float*>
                    pathValue : values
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

    private:

        // The pointers are made again on each call. In a field,
        // those of a copy would still point to the original

        std::map<std::list<std::string>, float*>
            _getValues()
        {
            std::map<std::list<std::string>, float*> values;

            values[{ "BodyShape", "Gender" }] =
                &this->_morfo.Gender;
            values[{ "BodyShape", "Height" }] =
                &this->_morfo.Altura.Valor;
            values[{ "BodyShape", "Breasts" }] =
                &this->_morfo.TamPeitos.Valor;

            values[{ "Muscles", "Overall" }] =
                &this->_morfo.Musculos.Valor;
            values[{ "Muscles", "Trunk" }] =
                &this->_morfo.MuscTronco.Valor;
            values[{ "Muscles", "Legs" }] =
                &this->_morfo.MuscPernas.Valor;

            values[{ "Fat", "Overall" }] =
                &this->_morfo.Gordura.Valor;
            values[{ "Fat", "Trunk" }] =
                &this->_morfo.GordTronco.Valor;
            values[{ "Fat", "Legs" }] =
                &this->_morfo.GordPernas.Valor;
            values[{ "Fat", "Face" }] =
                &this->_morfo.GordFace.Valor;

            values[{ "FaceShape", "Chin" }] =
                &this->_morfo.Queixo.Valor;

            values[{ "Mouth", "Size" }] =
                &this->_morfo.TamBoca.Valor;
            values[{ "Mouth", "Width" }] =
                &this->_morfo.LarBoca.Valor;

            values[{ "Eyes", "Size" }] =
                &this->_morfo.TamOlhos.Valor;
            values[{ "Eyes", "Inclination" }] =
                &this->_morfo.IncOlhos.Valor;

            values[{ "Nose", "Size" }] =
                &this->_morfo.TamNariz.Valor;
            values[{ "Nose", "Width" }] =
                &this->_morfo.LarNariz.Valor;
            values[{ "Nose", "Inclination" }] =
                &this->_morfo.IncNariz.Valor;

            values[{ "HairShape", "Size" }] =
                &this->_morfo.TamCabelo.Valor;
            values[{ "HairShape", "Curlyness" }] =
                &this->_morfo.OndCabelo.Valor;
            values[{ "HairShape", "Baldness" }] =
                &this->_morfo.Careca;

            values[{ "Clothes", "Nakedness" }] =
                &this->_morfo.Pelado;

            values[{ "SkinColor", "Melanin" }] =
                &this->_morfo.SkinMelanin;
            values[{ "SkinColor", "Hue" }] =
                &this->_morfo.SkinHue;

            values[{ "EyeColor", "Melanin" }] =
                &this->_morfo.EyesMelanin;
            values[{ "EyeColor", "Hue" }] =
                &this->_morfo.EyesHue;

            values[{ "HairColor", "Melanin" }] =
                &this->_morfo.HairMelanin;
            values[{ "HairColor", "Hue" }] =
                &this->_morfo.HairHue;

            return values;
        }
};
