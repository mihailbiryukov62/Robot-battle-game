#pragma once

#include "Visualization/RenderTheme.hpp"

class FileVisualization {
public:
    RenderTheme createTheme() const {
        RenderTheme theme;
        theme.loadFromFile("config/visualization.txt");
        return theme;
    }
};