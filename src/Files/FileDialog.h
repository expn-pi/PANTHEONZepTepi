#pragma once

#include <string>
#include <vector>
#include <optional>

#include <GL/glut.h>

#include "AuxAvatarFile.h"

#include "../Drawing/Vertex.h"
#include "../Auxiliary/AuxDraw.h"
#include "../Components/Button.h"
#include "../Input/MouseManager.h"
#include "../Customization/Avatar.h"
#include "../Components/TextField.h"

// The window where the name of the file is typed

class FileDialog
{
    private:

        int _x = 420;
        int _y = 220;

        bool _isVisible = false;

        // When it is not saving, it is opening

        bool _isSaving = false;

        TextField _nameTextField = TextField(430, 350);

        Button _openButton = Button(420, 280, "Abrir");

        Button _saveButton = Button(420, 280, "Salvar");

        Button _cancelButton = Button(420, 210, "Cancela");

    public:

        // Show

        void ShowToOpen()
        {
            this->_isVisible = true;

            this->_isSaving = false;
        }

        void ShowToSave()
        {
            this->_isVisible = true;

            this->_isSaving = true;
        }

        // Get

        bool GetIsVisible()
        {
            return this->_isVisible;
        }

        // Keyboard

        void UpdateText(unsigned char key)
        {
            this->_nameTextField.UpdateText(key);
        }

        // Run

        // Returns the avatar that was opened, if any

        std::optional<Avatar>
            Run(MouseManager mouse, Avatar avatar)
        {
            this->_drawBox();

            this->_nameTextField.Draw();

            this->_runCancel(mouse);

            if (this->_isSaving)
            {
                this->_runSave(mouse, avatar);

                return std::nullopt;
            }
            else
            {
                return this->_runOpen(mouse, avatar);
            }
        }

    private:

        // Run

        void _runCancel(MouseManager mouse)
        {
            this->_cancelButton.Draw();

            bool isClicked =
                this->_cancelButton.GetIsClicked(mouse);

            if (isClicked)
            {
                this->_isVisible = false;
            }
        }

        // The window stays visible when the file is not saved

        void _runSave(MouseManager mouse, Avatar avatar)
        {
            this->_saveButton.Draw();

            bool isClicked =
                this->_saveButton.GetIsClicked(mouse);

            if (isClicked)
            {
                std::string name =
                    this->_nameTextField.GetText();

                const char* nameText = name.c_str();

                bool isSaved =
                    AuxAvatarFile::Save(nameText, avatar);

                this->_isVisible = !isSaved;
            }
        }

        // The window stays visible when the file does not exist

        std::optional<Avatar>
            _runOpen(MouseManager mouse, Avatar avatar)
        {
            this->_openButton.Draw();

            bool isClicked =
                this->_openButton.GetIsClicked(mouse);

            if (isClicked)
            {
                std::string name =
                    this->_nameTextField.GetText();

                const char* nameText = name.c_str();

                std::optional<Avatar> openedAvatar =
                    AuxAvatarFile::Open(nameText, avatar);

                bool isOpened = openedAvatar.has_value();

                this->_isVisible = !isOpened;

                return openedAvatar;
            }
            else
            {
                return std::nullopt;
            }
        }

        // Draw

        void _drawBox()
        {
            float x_0 = (float)this->_x;
            float y_0 = (float)this->_y;

            float x_1 = x_0 + 100.0f;
            float y_1 = y_0 + 100.0f;

            float x_2 = x_0 + 200.0f;
            float y_2 = y_0 + 200.0f;

            std::vector<Vertex> vertices =
            {
                Vertex(x_0, y_0), Vertex(x_0, y_1),
                Vertex(x_1, y_2), Vertex(x_2, y_2),
                Vertex(x_2, y_1), Vertex(x_1, y_0)
            };

            glColor3f(0.8f, 0.8f, 0.8f);

            AuxDraw::DrawPolygon(GL_POLYGON, vertices);

            glColor3f(0.0f, 0.0f, 0.0f);

            AuxDraw::DrawPolygon(GL_LINE_LOOP, vertices);
        }
};
