#pragma once

#include "Field.hpp"
#include "LevelResult.hpp"
#include "KeyBindings.hpp"

#include <map>
#include <string>
#include <vector>
#include <optional>

enum class RenderMode {
    Normal,
    HighlightEnemies,
    HighlightImpassable,
    HighlightStatusCells
};

class CLIRenderer {
private:
    const Field& thisField;
    const std::string& gameMessage;
    const KeyBindings& keyBindings;
    RenderMode currentMode;

    using RobotLabels = std::map<const Robot*, std::string>;
    using FactoryLabels = std::map<const Factory*, std::string>;

    void clearScreen() const;
    void drawCell(size_t y, size_t x, const RobotLabels& robotLabels, 
        const FactoryLabels& factoryLables, size_t cellWidth, 
        const std::optional<Point>& cursorPosition) const;
    void drawColoredSymbol(const std::string& color, char symbol) const;
    void drawLegend() const;
    void drawHelp() const;
    void drawPlayerInfo() const;
    void drawPlayerAbilities() const;
    void drawPlayerStatuses() const;
    void drawPlayerInventory() const;

    char getRobotSymbol(const Robot* robot) const;
    std::string getRobotColor(const Robot* robot) const;

    std::vector<std::string> buildHealthPanel(RobotLabels& robotLabels, FactoryLabels& factoryLables) const;
    std::string makeHealthLine(const std::string& label, const std::string& color, const Point& position,
                               int currentHP, int maxHP) const;
    std::string makeHealthBar(int currentHP, int maxHP) const;
    void drawMapCell(const std::string& color, const std::string& symbol, size_t cellWidth, bool selected = false) const;

    std::string getAbilityKeyLabel(Abilities ability) const;
    std::string getItemKeyLabel(ItemType item) const;
    void drawControlsWarning() const;
public:
    CLIRenderer(const Field& field, const std::string& message, const KeyBindings& bindings);
    void render(const std::optional<Point>& cursorPosition = std::nullopt) const;
    void drawAbilityMenu(const Robot* robot);
    void drawMessage() const;

    void cycleRenderMode();
    RenderMode getRenderMode() const;
    void drawResult(LevelResult result) const;
};