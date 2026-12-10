#pragma once

#include "Field/Field.hpp"
#include "Game/LevelResult.hpp"
#include "Input/KeyBindings.hpp"
#include "Visualization/RenderTheme.hpp"

#include <map>
#include <string>
#include <vector>
#include <optional>

class CLIRenderer {
private:
    const Field& thisField;
    const std::string& gameMessage;
    const KeyBindings& keyBindings;
    RenderTheme theme;
    RenderMode currentMode;

    using RobotLabels = std::map<const Robot*, std::string>;
    using FactoryLabels = std::map<const Factory*, std::string>;

    const RenderStyle& getStyle(RenderObject object) const;
    const RenderStyle& getRobotStyle(const Robot* robot) const;

    void drawLegendItem(RenderObject object, const std::string& description) const;
    void drawThemeWarning() const;

    void clearScreen() const;
    void drawCell(size_t y, size_t x, const RobotLabels& robotLabels, 
        const FactoryLabels& factoryLables, size_t cellWidth, 
        const std::optional<Point>& cursorPosition) const;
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
    void drawMapCell(const std::string& color, const std::string& symbol, size_t cellWidth, bool selected = false) const;

    std::string getAbilityKeyLabel(Abilities ability) const;
    std::string getItemKeyLabel(ItemType item) const;
    void drawControlsWarning() const;
public:
    CLIRenderer(const Field& field, const std::string& message, const KeyBindings& bindings, RenderTheme theme = RenderTheme{});
    void render(const std::optional<Point>& cursorPosition = std::nullopt) const;
    void drawAbilityMenu(const Robot* robot);
    void drawMessage() const;

    void cycleRenderMode();
    RenderMode getRenderMode() const;
    void drawResult(LevelResult result) const;
};