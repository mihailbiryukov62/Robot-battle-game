#pragma once

#include "CLIRenderer.hpp"
#include "StdVisualization.hpp"
#include "FileVizualization.hpp"

template<class Visualization = StandardVisualization>
class GameRenderer : public CLIRenderer {
public:
    GameRenderer(const Field& field, const std::string& message, const KeyBindings& bindings) :
    CLIRenderer(field, message, bindings, Visualization{}.createTheme()) {}
};