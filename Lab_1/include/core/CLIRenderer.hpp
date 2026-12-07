#pragma once
#include "Field.hpp"
#include "LevelResult.hpp"
#include <map>
#include <string>
#include <vector>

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

    using RobotLabels = std::map<const Robot*, std::string>;
    using FactoryLabels = std::map<const Factory*, std::string>;

    void clearScreen();
    void drawCell(size_t y, size_t x, const RobotLabels& robotLabels, const FactoryLabels& factoryLables, size_t cellWidth);
    void drawColoredSymbol(const std::string& color, char symbol);
    void drawLegend();
    void drawHelp();
    void drawPlayerInfo();
    void drawPlayerAbilities();
    void drawPlayerStatuses();
    void drawPlayerInventory();

    char getRobotSymbol(const Robot* robot) const;
    std::string getRobotColor(const Robot* robot) const;

    std::vector<std::string> buildHealthPanel(RobotLabels& robotLabels, FactoryLabels& factoryLables) const;
    std::string makeHealthLine(const std::string& label, const std::string& color, const Point& position,
                               int currentHP, int maxHP) const;
    std::string makeHealthBar(int currentHP, int maxHP) const;
    void drawMapCell(const std::string& color, const std::string& symbol, size_t cellWidth, bool selected = false);
public:
    CLIRenderer(Field& field, const std::string& message);
    void render();
    void drawAbilityMenu(const Robot* robot);
    void drawMessage() const;

    void cycleRenderMode();
    RenderMode getRenderMode() const;
    void drawResult(LevelResult result) const;
};