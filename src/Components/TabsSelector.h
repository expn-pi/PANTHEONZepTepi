#pragma once

#include <memory>
#include <string>
#include <vector>
#include <optional>

#include "Tab.h"
#include "../Tabs/BodyTab.h"
#include "../Tabs/FaceTab.h"
#include "../Tabs/FileTab.h"
#include "../Tabs/HairTab.h"
#include "../Tabs/ColorsTab.h"
#include "../Tabs/ClothesTab.h"
#include "../Customization/Avatar.h"

class TabsSelector
{
    private:
        
        std::vector<std::string> _tabsNames;
    
        std::vector<std::shared_ptr<Tab>> _tabs;

        std::string _currentTabName;
    
        size_t _currentTabIndex;
    
        size_t _tabsSize;

    public:

        TabsSelector()
        {
            this->_tabsNames =
            {
                "Fisico", "Face", "Cabelos", "Roupas",
                "Cores", "Arquivo"
            };
            
            this->_tabsSize = this->_tabsNames.size();

            this->_createTabs();

            this->_currentTabIndex = 0;
            
            this->_currentTabName =
                this->_tabsNames[this->_currentTabIndex];
        }

        // Set

        void SetInterpolation(InterpolationCommand command)
        {
            for (std::shared_ptr<Tab> tab : this->_tabs)
            {
                tab->SetInterpolation(command);
            }
        }

        // Get

        bool GetIsCurrent(std::string tabName)
        {
            return this->_currentTabName == tabName;
        }

        // Keyboard

        void UpdateText(unsigned char key)
        {
            std::shared_ptr<Tab> currentTab =
                this->_tabs[this->_currentTabIndex];

            currentTab->UpdateText(key);
        }

        // Run

        void RunTabs(MouseManager mouse)
        {
            this->_updateCurrentTab(mouse);

            this->_drawTabs();
        }

        std::optional<InterpolationCommand> Run(
            MouseManager mouse
        )
        {
            std::shared_ptr<Tab> currentTab =
                this->_tabs[this->_currentTabIndex];

            return currentTab->Run(mouse);
        }

        // Returns the avatar that was opened, if any

        std::optional<Avatar> RunFiles(
            MouseManager mouse, Avatar avatar
        )
        {
            std::shared_ptr<Tab> currentTab =
                this->_tabs[this->_currentTabIndex];

            return currentTab->RunFiles(mouse, avatar);
        }

    private:

        void _createTabs()
        {
            int tabsHeight = 420;
            
            std::vector<std::vector<int>> tabsPositions =
            {
                { 20, tabsHeight }, { 109, tabsHeight },
                { 188, tabsHeight }, { 290, tabsHeight },
                { 382, tabsHeight }, { 460, tabsHeight }
            };
            
            for (size_t i = 0; i < this->_tabsSize; i++)
            {
                std::string tabName = this->_tabsNames[i];
                
                std::vector<int> tabPosition = tabsPositions[i];
                
                int tab_x = tabPosition[0];
                int tab_y = tabPosition[1];
                
                std::shared_ptr<Tab> tab =
                    this->_createTab(tab_x, tab_y, tabName);
                
                this->_tabs.push_back(tab);
            }
        }

        std::shared_ptr<Tab> _createTab(
            int x, int y, std::string name
        )
        {
            bool isBody = name == "Fisico";
            bool isFace = name == "Face";
            bool isHair = name == "Cabelos";
            bool isClothes = name == "Roupas";
            bool isColors = name == "Cores";
            bool isFile = name == "Arquivo";

            if (isBody)
            {
                return std::make_shared<BodyTab>(x, y, name);
            }
            else if (isFace)
            {
                return std::make_shared<FaceTab>(x, y, name);
            }
            else if (isHair)
            {
                return std::make_shared<HairTab>(x, y, name);
            }
            else if (isClothes)
            {
                return std::make_shared<ClothesTab>(x, y, name);
            }
            else if (isColors)
            {
                return std::make_shared<ColorsTab>(x, y, name);
            }
            else if (isFile)
            {
                return std::make_shared<FileTab>(x, y, name);
            }
            else
            {
                return std::make_shared<Tab>(x, y, name);
            }
        }

        void _updateCurrentTab(MouseManager mouse)
        {
            for (size_t i = 0; i < this->_tabsSize; i++)
            {
                std::shared_ptr<Tab> tab = this->_tabs[i];
                
                bool isClicked = tab->GetIsClicked(mouse);

                if (isClicked)
                {
                    this->_currentTabIndex = i;
                    
                    this->_currentTabName = this->_tabsNames[i];
                }
            }
        }

        void _drawTabs()
        {
            for (size_t i = 0; i < this->_tabsSize; i++)
            {
                std::shared_ptr<Tab> tab = this->_tabs[i];

                bool isCurrent = i == this->_currentTabIndex;

                tab->Draw(isCurrent);
            }
        }
};
