#pragma once

#include <string>
#include <optional>

#include "../Components/Tab.h"
#include "../Components/Button.h"
#include "../Files/FileDialog.h"
#include "../Input/MouseManager.h"
#include "../Customization/Avatar.h"

class FileTab : public Tab
{
    private:

        Button _openButton = Button(90, 300, "Abrir");

        Button _saveButton = Button(50, 200, "Salvar");

        FileDialog _fileDialog;

    public:

        FileTab(int x, int y, std::string name) : Tab(x, y, name){}

        // Keyboard

        void UpdateText(unsigned char key) override
        {
            this->_fileDialog.UpdateText(key);
        }

        // Run

        std::optional<Avatar> RunFiles(
            MouseManager mouse, Avatar avatar
        ) override
        {
            bool isDialogVisible =
                this->_fileDialog.GetIsVisible();

            if (isDialogVisible)
            {
                return this->_fileDialog.Run(mouse, avatar);
            }
            else
            {
                this->_runButtons(mouse);

                return std::nullopt;
            }
        }

    private:

        void _runButtons(MouseManager mouse)
        {
            this->_openButton.Draw();
            this->_saveButton.Draw();

            bool isOpenClicked =
                this->_openButton.GetIsClicked(mouse);

            if (isOpenClicked)
            {
                this->_fileDialog.ShowToOpen();
            }

            bool isSaveClicked =
                this->_saveButton.GetIsClicked(mouse);

            if (isSaveClicked)
            {
                this->_fileDialog.ShowToSave();
            }
        }
};
