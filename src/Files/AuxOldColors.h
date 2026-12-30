#pragma once

#include <stdlib.h>

#include <string>
#include <vector>

#include "../Drawing/Color.h"
#include "../Auxiliary/AuxStr.h"

// The files of version 0.1 keep each color as the quantities of
// the four colors of a palette

class AuxOldColors
{
    public:

        static Color GetSkinColor(char* text)
        {
            std::vector<std::string> names =
                { "branca", "indigena", "negra", "oriental" };

            std::vector<Color> colors =
            {
                Color(1.0f, 0.9f, 0.8f),
                Color(0.8f, 0.4f, 0.2f),
                Color(0.3f, 0.1f, 0.0f),
                Color(1.0f, 0.87f, 0.55f)
            };

            return
                AuxOldColors::
                    _getColor(text, "pele", names, colors);
        }

        static Color GetEyesColor(char* text)
        {
            std::vector<std::string> names =
                { "negros", "verdes", "azuis", "castanhos" };

            std::vector<Color> colors =
            {
                Color(0.0f, 0.0f, 0.0f),
                Color(0.0f, 0.5f, 0.0f),
                Color(0.0f, 0.0f, 0.7f),
                Color(0.47f, 0.27f, 0.0f)
            };

            return
                AuxOldColors::
                    _getColor(text, "olhos", names, colors);
        }

        static Color GetHairColor(char* text)
        {
            std::vector<std::string> names =
                { "negros", "castanhos", "loiros", "ruivos" };

            std::vector<Color> colors =
            {
                Color(0.0f, 0.0f, 0.0f),
                Color(0.4f, 0.2f, 0.2f),
                Color(1.0f, 1.0f, 0.0f),
                Color(1.0f, 0.0f, 0.0f)
            };

            return
                AuxOldColors::
                    _getColor(text, "cabelos", names, colors);
        }

    private:

        static Color _getColor(
            char* text, const char* partName,
            std::vector<std::string> names,
            std::vector<Color> colors
        )
        {
            char partText[1000];

            AuxStr::Atributo(text, partName, partText);

            std::vector<int> quantities;

            int quantitiesSum = 0;

            for (std::string name : names)
            {
                int quantity =
                    AuxOldColors::_getQuantity(partText, name);

                quantities.push_back(quantity);

                quantitiesSum += quantity;
            }

            // When all of them are 1, the file does not have them

            bool isMissing = quantitiesSum == 0;

            if (isMissing)
            {
                quantities = { 1, 1, 1, 1 };
            }

            return Color::GetBalancedColor(quantities, colors);
        }

        static int _getQuantity(char* partText, std::string name)
        {
            char quantityText[1000];

            const char* tag = name.c_str();

            AuxStr::Atributo(partText, tag, quantityText);

            double quantity = atof(quantityText);

            return (int)quantity;
        }
};
