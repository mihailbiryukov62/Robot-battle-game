#pragma once
#include "Field.hpp"

enum class RenderMode {
    Normal,
    HighlightEnemies,
    HighlightImpassable,
    HighlightStatusCells
};

class CLIRenderer {
private:
    Field& thisField;
    const std::string& gameMessage;
    RenderMode currentMode;

    void clearScreen();
    void drawCell(size_t y, size_t x);
    void drawColoredSymbol(const std::string& color, char symbol);
    void drawLegend();
    void drawHelp();
    void drawPlayerInfo();
    void drawPlayerAbilities();
    void drawPlayerStatuses();
    void drawPlayerInventory();

    char getRobotSymbol(const Robot* robot) const;
    std::string getRobotColor(const Robot* robot) const;
public:
    CLIRenderer(Field& field, const std::string& message);
    void render();
    void drawAbilityMenu(const Robot* robot);
    void drawMessage() const;

    void cycleRenderMode();
    RenderMode getRenderMode() const;
};