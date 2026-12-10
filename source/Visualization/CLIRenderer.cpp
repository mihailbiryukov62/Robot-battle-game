#include "Visualization/CLIRenderer.hpp"
#include "Items/ItemCreator.hpp"
#include <map>
#include <iostream>
#include <algorithm>
#include <utility>

namespace {
    constexpr size_t MAP_CELL_WIDTH = 4;

    const std::string ESCAPE_CODE = "\033[2J\033[H";
    const std::string RESET_COLOR = "\033[0m";
    const std::string INVERSE_COLOR = "\033[7m";

    const std::vector<std::pair<Abilities, std::string>> ABILITY_LIST = {
        {Abilities::AOE_Hit, "Круговой удар"},
        {Abilities::LongHit, "Дальний удар"},
        {Abilities::Heal, "Лечение"},
        {Abilities::Teleportation, "Телепортация"}
    };
}

CLIRenderer::CLIRenderer(const Field& field, const std::string& message, const KeyBindings& bindings, RenderTheme theme) :
    thisField(field), gameMessage(message), keyBindings(bindings),
    theme(std::move(theme)), currentMode(RenderMode::Normal) {}

void CLIRenderer::render(const std::optional<Point>& cursorPosition) const {
    clearScreen();

    RobotLabels robotLabels;
    FactoryLabels factoryLabels;

    const auto healthPanel = buildHealthPanel(robotLabels, factoryLabels);

    size_t cellWidth = MAP_CELL_WIDTH;

    const size_t fieldWidth = thisField.getWidth() * cellWidth;
    const size_t rowCount = std::max(thisField.getHeight(), healthPanel.size());

    for (size_t y = 0; y < rowCount; ++y) {
        if (y < thisField.getHeight()) {
            for (size_t x = 0; x < thisField.getWidth(); ++x) {
                drawCell(y, x, robotLabels, factoryLabels, cellWidth, cursorPosition);
            }
        } else {
            std::cout << std::string(fieldWidth, ' ');
        }

        std::cout << " | ";

        if (y < healthPanel.size()) {
            std::cout << healthPanel[y];
        }

        std::cout << "\n";
    }

    std::cout << "\n";

    drawLegend();
    std::cout << "\n";

    drawHelp();
    std::cout << "\n";

    drawPlayerInfo();
    std::cout << "\n";

    drawPlayerStatuses();
    std::cout << "\n";

    drawPlayerInventory();
    std::cout << "\n";

    drawPlayerAbilities();
    std::cout << "\n";

    drawMessage();
}

void CLIRenderer::clearScreen() const {
    std::cout << ESCAPE_CODE;
}

void CLIRenderer::drawCell(size_t y, size_t x, const RobotLabels& robotLabels,
    const FactoryLabels& factoryLabels, size_t cellWidth,
    const std::optional<Point>& cursorPosition) const 
{
    const Point position{ static_cast<int>(x), static_cast<int>(y)};
    const bool cursorHere = cursorPosition && *cursorPosition == position;
    const bool visible = thisField.isVisible(position);

    if (visible) {
        const Robot* robot = thisField.getRobotAtPoint(position);

        if (robot) {
            const auto& style = getRobotStyle(robot);
            std::string label = style.symbol;
            const auto iter = robotLabels.find(robot);
            if (iter != robotLabels.end()) label = iter->second;
            drawMapCell(style.color, label, cellWidth, cursorHere);
            return;
        }

        const Factory* factory = thisField.getFactoryAt(position);

        if (factory) {
            const auto& style = getStyle(RenderObject::Factory);
            std::string label = style.symbol;
            const auto iter = factoryLabels.find(factory);
            if (iter != factoryLabels.end()) label = iter->second;
            drawMapCell(style.color, label, cellWidth, cursorHere);
            return;
        }
    }

    if (cursorHere) {
        const auto& style = getStyle(RenderObject::Cursor);
        drawMapCell(style.color, style.symbol, cellWidth);
        return;
    }

    if (!thisField.isExplored(position)) {
        const auto& style = getStyle(RenderObject::Fog);
        drawMapCell(style.color, style.symbol, cellWidth);
        return;
    }

    const Cell& cell = thisField.getCell(position);

    if (!visible) {
        RenderObject object = cell.isPassable() ? RenderObject::ExploredPassable : RenderObject::ExploredImpassable;
        const auto& style = getStyle(object);
        drawMapCell(style.color, style.symbol, cellWidth);
        return;
    }

    if (!cell.isPassable()) {
        const auto& style = getStyle(RenderObject::Impassable);
        drawMapCell(style.color, style.symbol, cellWidth);
        return;
    }

    RenderObject object = RenderObject::Passable;

    if (cell.hasStatuses()) {
        object = cell.getStatusCount() >= 2 ? RenderObject::StatusesCell : RenderObject::StatusCell;
    }

    const auto& style = getStyle(object);
    std::string label = std::to_string(cell.getMovementCost());

    if (style.symbol != "COST") label = style.symbol + label;
    drawMapCell(style.color, label, cellWidth);
}

void CLIRenderer::drawLegend() const {
    drawLegendItem(RenderObject::Player, "Игрок");
    drawLegendItem(RenderObject::Enemy, "Противники");
    drawLegendItem(RenderObject::Teammate, "Союзники");
    drawLegendItem(RenderObject::Factory, "Заводы");

    std::cout << "\n";

    drawLegendItem(RenderObject::Passable, "Проходимая (цифра - цена хода)");
    drawLegendItem(RenderObject::Impassable, "Непроходимая");

    std::cout << "\n";

    drawLegendItem(RenderObject::StatusCell, "Клетка с 1 статусом");
    drawLegendItem(RenderObject::StatusesCell, "Клетка с 2 статусами");
    drawLegendItem(RenderObject::Cursor, "Курсор прицеливания");

    std::cout << "\n";
}

void CLIRenderer::drawLegendItem(RenderObject object, const std::string& description) const {
    const auto& style = getStyle(object);
    std::string symbol = style.symbol;

    if (symbol == "COST") symbol = "1/2/3";

    std::cout << style.color << symbol << RESET_COLOR << " - " << description << "   ";
}

void CLIRenderer::drawHelp() const {
    std::string modeName;

    switch (currentMode) {
        case RenderMode::Normal:
            modeName = "обычный";
            break;

        case RenderMode::HighlightEnemies:
            modeName = "подсветка врагов";
            break;

        case RenderMode::HighlightImpassable:
            modeName = "подсветка стен";
            break;

        case RenderMode::HighlightStatusCells:
            modeName = "подсветка клеток статусов";
            break;
    }

    std::cout
        << "Режим: " << modeName << "\n";

    std::cout
        << "Движение: "
        << keyBindings.getKeyLabel(KeyAction::MoveUp)
        << " - вверх, "
        << keyBindings.getKeyLabel(KeyAction::MoveDown)
        << " - вниз, "
        << keyBindings.getKeyLabel(KeyAction::MoveLeft)
        << " - влево, "
        << keyBindings.getKeyLabel(KeyAction::MoveRight)
        << " - вправо\n";

    std::cout
        << keyBindings.getKeyLabel(KeyAction::Wait)
        << " - завершить ход | "
        << keyBindings.getKeyLabel(KeyAction::ConfirmTarget)
        << " - подтвердить цель\n";

    std::cout
        << keyBindings.getKeyLabel(KeyAction::CycleRenderMode)
        << " - режим отображения | "
        << keyBindings.getKeyLabel(KeyAction::Exit)
        << " - выход\n";

    std::cout
        << keyBindings.getKeyLabel(KeyAction::Save)
        << " - сохранение | "
        << keyBindings.getKeyLabel(KeyAction::Load)
        << " - загрузка\n";

    drawControlsWarning();
    drawThemeWarning();
}

void CLIRenderer::drawPlayerInfo() const {
    const Robot* player = thisField.getPlayer();
    
    if (!player) {
        std::cout << "Игрок HP: 0 (уничтожен)\n";
        return;
    }

    std::cout << "Игрок HP:  " << player->getCurrentHP() << "|" << player->getMaxHP() <<
    " Energy: " << player->getCurrentEnergy() << "|" << player->getMaxEnergy() <<
    " Speed: " << player->getCurrentSpeed() << "|" << player->getMaxSpeed() <<
    " Attack: " << player->getAttackPower() << "\n";
}

void CLIRenderer::drawPlayerAbilities() const {
    const Robot* player = thisField.getPlayer();

    if (!player) return;

    std::cout << "Изученные способности:\n";

    std::vector<Abilities> abilities =
        player->getAbilities();

    for (Abilities ability : abilities) {
        const IAbility* abilityPtr = player->getAbility(ability);

        if (!abilityPtr) continue;

        std::cout << "(" << getAbilityKeyLabel(ability)
            << ") " << abilityPtr->getName()
            << "  " << abilityPtr->getCurrentState() << "\n";
    }

    std::cout << "\n";
}
void CLIRenderer::drawMessage() const {
    if (!gameMessage.empty()) {
        std::cout << gameMessage;
    }
}

void CLIRenderer::drawAbilityMenu(
    const Robot* robot
) {
    clearScreen();

    if (!robot) return;

    drawControlsWarning();
    drawThemeWarning();

    std::cout << "!!! Выбор способности для изучения/улучшения !!!\n\n";

    for (const auto& entry : ABILITY_LIST) {
        Abilities ability = entry.first;

        std::cout << "(" << getAbilityKeyLabel(ability)
            << ") " << entry.second << " -- ";

        const IAbility* abilityPtr = robot->getAbility(ability);

        if (abilityPtr) {
            std::cout << abilityPtr->getCurrentState();
        } else {
            std::cout << "Не изучен";
        }

        std::cout << "\n";
    }

    std::cout << "\nНажмите соответствующую клавишу для выбора способности.\n";
    std::cout << "\n" << keyBindings.getKeyLabel(KeyAction::Save) << " - сохранить игру\n"
              << keyBindings.getKeyLabel(KeyAction::Load) << " - загрузить игру\n"
              << keyBindings.getKeyLabel(KeyAction::Exit) << " - выйти в меню\n";
              
    drawMessage();
}

void CLIRenderer::drawPlayerStatuses() const {
    const Robot* player = thisField.getPlayer();
    if (!player) return;

    const auto& statuses = player->getStatuses();
    if (statuses.empty()) {
        std::cout << "Статусы: нет\n";
        return;
    }

    std::cout << "Статусы:\n";
    for (const auto& s : statuses) {
        std::cout << "  - " << s->getName() << ": " << s->getDescription() << "\n";
    }
}

RenderMode CLIRenderer::getRenderMode() const {
    return currentMode;
}

void CLIRenderer::cycleRenderMode() {
    switch (currentMode) {
        case RenderMode::Normal:
            currentMode = RenderMode::HighlightEnemies;
            break;
        case RenderMode::HighlightEnemies:
            currentMode = RenderMode::HighlightImpassable;
            break;
        case RenderMode::HighlightImpassable:
            currentMode = RenderMode::HighlightStatusCells;
            break;
        case RenderMode::HighlightStatusCells:
            currentMode = RenderMode::Normal;
            break;
    }
}

void CLIRenderer::drawPlayerInventory() const {
    const Robot* player = thisField.getPlayer();

    if (!player) return;

    const auto& inventory = player->getInventory();

    if (inventory.empty()) {
        std::cout << "Инвентарь: пуст\n";
        return;
    }

    std::cout << "Инвентарь:\n";

    for (const auto& item : inventory) {
        std::cout << "  (" << getItemKeyLabel(item->getType())
            << ") " << item->getName() << "\n";
    }
}

std::string CLIRenderer::makeHealthLine(const std::string& label, const std::string& color,
    const Point& position, int currentHP, int maxHP) const {

    return color + label + RESET_COLOR + " " +
        std::to_string(currentHP) + "/" + std::to_string(maxHP) +
        " HP (" + std::to_string(position.x) + ", " + std::to_string(position.y) + ")";
}

std::vector<std::string> CLIRenderer::buildHealthPanel(RobotLabels& robotLabels, FactoryLabels& factoryLabels) const {
    std::vector<std::string> panel;
    panel.push_back("ВИДИМЫЕ СУЩНОСТИ");
    panel.push_back("");

    int enemyIndex = 1;
    int teammateIndex = 1;
    int factoryIndex = 1;

    for (const Robot* robot : thisField.getAllRobots()) {
        if (!robot->isAlive()) continue;
        if (robot->getFaction() == Faction::Player) continue;

        const Point& position = robot->getPosition();
        if (!this->thisField.isVisible(position)) continue;

        std::string label;

        if (robot->getFaction() == Faction::Enemy) {
            label = std::string(1, getRobotSymbol(robot)) + std::to_string(enemyIndex++);
        } else {
            label = std::string(1, getRobotSymbol(robot)) + std::to_string(teammateIndex++);
        }

        robotLabels.emplace(robot, label);

        panel.push_back(makeHealthLine(label, getRobotColor(robot), position, robot->getCurrentHP(), robot->getMaxHP()));
    }

    for (const Factory* factory : thisField.getAllFactories()) {
        if (!factory->isAlive()) continue;

        bool factoryVisible = false;
        Point visiblePosition = factory->getPosition();

        for (const Point& point : factory->getOccupiedPoints()) {
            if (thisField.isVisible(point)) {
                factoryVisible = true;
                visiblePosition = point;
                break;
            }
        }
        
        if (!factoryVisible) continue;

        const auto& style = getStyle(RenderObject::Factory);

        std::string label = style.symbol + std::to_string(factoryIndex++);
        factoryLabels.emplace(factory, label);
        panel.push_back(makeHealthLine(label, style.color, visiblePosition, factory->getCurrentHP(), factory->getMaxHP()));
    }

    if (robotLabels.empty() && factoryLabels.empty()) {
        panel.push_back("Нет видимых сущностей");
    }

    return panel;
}

void CLIRenderer::drawMapCell(const std::string& color, const std::string& symbol, size_t cellWidth, bool selected) const {
    std::cout << color;

    if (selected) {
        std::cout << INVERSE_COLOR;
    }

    std::cout << symbol << RESET_COLOR;

    if (symbol.size() < cellWidth) {
        std::cout << std::string(cellWidth - symbol.size(), ' ');
    }
}

void CLIRenderer::drawResult(LevelResult result) const {
    switch (result) {
        case LevelResult::Victory:
            std::cout << "\nПобеда!\n";
            break;
        
        case LevelResult::Defeat:
            std::cout << "\nПоражение!\n";
            break;

        case LevelResult::Exit:
            std::cout << "\nВыход из игры.\n";
            break;

        case LevelResult::Running:
            break;
    }
}

std::string CLIRenderer::getAbilityKeyLabel(
    Abilities ability
) const {
    switch (ability) {
        case Abilities::AOE_Hit:
            return keyBindings.getKeyLabel(
                KeyAction::AbilityAOE
            );

        case Abilities::LongHit:
            return keyBindings.getKeyLabel(
                KeyAction::AbilityLongHit
            );

        case Abilities::Heal:
            return keyBindings.getKeyLabel(
                KeyAction::AbilityHeal
            );

        case Abilities::Teleportation:
            return keyBindings.getKeyLabel(
                KeyAction::AbilityTeleportation
            );

        case Abilities::None:
            return "?";
    }

    return "?";
}

std::string CLIRenderer::getItemKeyLabel(ItemType item) const {
    switch (item) {
        case ItemType::HealthPotion:
            return keyBindings.getKeyLabel(
                KeyAction::ItemHealth
            );

        case ItemType::EnergyPotion:
            return keyBindings.getKeyLabel(
                KeyAction::ItemEnergy
            );

        case ItemType::AttackBoost:
            return keyBindings.getKeyLabel(
                KeyAction::ItemAttackBoost
            );

        case ItemType::None:
            return "?";
    }

    return "?";
}

void CLIRenderer::drawControlsWarning() const {
    if (keyBindings.hasLoadError()) {
        std::cout << "Внимание: не удалось загрузить "
                  << "конфигурацию управления.\n"
                  << "Используется стандартное управление.\n\n";
    }
}

const RenderStyle& CLIRenderer::getStyle(RenderObject object) const {
    return theme.getStyle(currentMode, object);
}

const RenderStyle& CLIRenderer::getRobotStyle(const Robot* robot) const {
    Faction faction = robot->getFaction();

    if (faction == Faction::Player) {
        return getStyle(RenderObject::Player);
    } else if (faction == Faction::Enemy) {
        return getStyle(RenderObject::Enemy);
    } else {
        return getStyle(RenderObject::Teammate);
    }
}

std::string CLIRenderer::getRobotColor(const Robot* robot) const {
    return getRobotStyle(robot).color;
}

char CLIRenderer::getRobotSymbol(const Robot* robot) const {
    return getRobotStyle(robot).symbol[0];
}

void CLIRenderer::drawThemeWarning() const {
    if (theme.hasLoadError()) {
        std::cout << "Внимание: не удалось загрузить конфигурацию визуализации.\n";
        std::cout << "Используется стандартная визуализация.\n\n";
    }
}