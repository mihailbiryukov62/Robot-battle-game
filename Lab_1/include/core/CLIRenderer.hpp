#pragma once
#include "Field.hpp"

class CLIRenderer {
private:
    const Field& thisField;
    const std::string& gameMessage;

    void clearScreen();
    void drawCell(size_t y, size_t x);
    void drawColoredSymbol(const std::string& color, char symbol);
    void drawLegend();
    void drawHelp();
    void drawPlayerInfo();
    void drawPlayerAbilities();
    void drawMessage() const;

    char getRobotSymbol(const Robot* robot) const;
    std::string getRobotColor(const Robot* robot) const;
public:
    CLIRenderer(const Field& field, const std::string& message);
    void render();
    void drawAbilityMenu(const Robot* robot);
};