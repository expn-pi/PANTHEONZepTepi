#pragma once

#include <string>
#include <vector>

#include "Tab.h"

class TabsSelector
{
    private:
        
        std::vector<std::string> _tabsNames;
    
        std::vector<Tab> _tabs;

        std::string _currentTabName;
    
        size_t _currentTabIndex;
    
        size_t _tabsSize;

    public:

        TabsSelector()
        {
            this->_tabsNames =
            {
                "Fisico", "Face", "Cabelos", "Roupas",
                "Cores", "Corpo-Virtual"
            };
            
            this->_tabsSize = this->_tabsNames.size();

            this->_createTabs();

            this->_currentTabIndex = 0;
            
            this->_currentTabName =
                this->_tabsNames[this->_currentTabIndex];
        }

        // Get

        bool GetIsCurrent(std::string tabName)
        {
            return this->_currentTabName == tabName;
        }

        // Run

        void Run(MouseManager mouse)
        {
            this->_updateCurrentTab(mouse);

            this->_drawTabs();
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
                
                Tab tab = Tab(tab_x, tab_y, tabName);
                
                this->_tabs.push_back(tab);
            }
        }

        void _updateCurrentTab(MouseManager mouse)
        {
            for (size_t i = 0; i < this->_tabsSize; i++)
            {
                Tab& tab = this->_tabs[i];
                
                bool isClicked = tab.GetIsClicked(mouse);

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
                Tab& tab = this->_tabs[i];

                bool isCurrent = i == this->_currentTabIndex;

                tab.Draw(isCurrent);
            }
        }
};
