#include "core/CLIRenderer.hpp"
#include "Items/ItemCreator.hpp"
#include <map>
#include <iostream>
#include <algorithm>
#include <utility>

constexpr char PLAYER_SYMBOL = '@';
constexpr char ENEMY_SYMBOL = 'E';
constexpr char TEAMMATE_SYMBOL = 'T';
constexpr char FACTORY_SYMBOL = 'F';

constexpr char PASSABLE_CELL_SYMBOL = '.';
constexpr char IMPASSABLE_CELL_SYMBOL = '#';

constexpr char FOG_SYMBOL = ' ';
constexpr char EXPLORED_SYMBOL = '.'; 

constexpr int HEALTH_BAR_WITDH = 10;
constexpr size_t MAP_CELL_WIDTH = 4;

const std::string ESCAPE_CODE = "\033[2J\033[H";
const std::string RESET_COLOR = "\033[0m";

const std::string PLAYER_COLOR = "\033[36m";
const std::string ENEMY_COLOR = "\033[31m";
const std::string TEAMMATE_COLOR = "\033[32m";
const std::string FACTORY_COLOR = "\033[35m";
const std::string CURSOR_COLOR = "\033[90m";

const std::string PASSABLE_CELL_COLOR = "\033[37m";
const std::string IMPASSABLE_CELL_COLOR = "\033[33m";

const std::string FOG_COLOR = "\033[90m";
const std::string EXPLORED_DIM_COLOR = "\033[2m\033[90m";

const std::string STATUS_CELL_COLOR = "\033[38;2;244;164;96m";
const std::string STATUSES_CELL_COLOR = "\033[38;2;255;102;0m";

const std::string ENEMY_HIGHLIGHT_COLOR = "\033[1;97;41m";
const std::string IMPASSABLE_HIGHLIGHT_COLOR = "\033[1;30;103m";
const std::string STATUS_CELL_HIGHLIGHT_COLOR = "\033[1;97;105m";

const std::string HEALTH_HIGH_COLOR = "\033[92m";
const std::string HEALTH_MEDIUM_COLOR = "\033[93m";
const std::string HEALTH_LOW_COLOR = "\033[91m";
const std::string HEALTH_EMPTY_COLOR = "\033[90m";

const std::string INVERSE_COLOR = "\033[7m";

CLIRenderer::CLIRenderer(const Field& field, const std::string& message, const KeyBindings& bindings) : 
    thisField(field), 
    gameMessage(message),
    keyBindings(bindings),
    currentMode(RenderMode::Normal)
    {}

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

std::string CLIRenderer::getRobotColor(const Robot* robot) const {
    Faction faction = robot->getFaction();
    if (faction == Faction::Player) {
        return PLAYER_COLOR;
    } else if (faction == Faction::Enemy) {
        return ENEMY_COLOR;
    } else {
        return TEAMMATE_COLOR;
    }
}

char CLIRenderer::getRobotSymbol(const Robot* robot) const {
    Faction faction = robot->getFaction();
    if (faction == Faction::Player) {
        return PLAYER_SYMBOL;
    } else if (faction == Faction::Enemy) {
        return ENEMY_SYMBOL;
    } else {
        return TEAMMATE_SYMBOL;
    }
}

void CLIRenderer::drawColoredSymbol(const std::string& color, char symbol) const {
    std::cout << color << symbol << " " << RESET_COLOR;
}

void CLIRenderer::drawCell(
    size_t y,
    size_t x,
    const RobotLabels& robotLabels,
    const FactoryLabels& factoryLabels,
    size_t cellWidth,
    const std::optional<Point>& cursorPosition
) const {
    const Point position{
        static_cast<int>(x),
        static_cast<int>(y)
    };

    const bool cursorHere =
        cursorPosition && *cursorPosition == position;

    const bool visible = thisField.isVisible(position);

    if (visible) {
        const Robot* robot =
            thisField.getRobotAtPoint(position);

        if (robot) {
            std::string color = getRobotColor(robot);

            if (currentMode == RenderMode::HighlightEnemies &&
                robot->getFaction() == Faction::Enemy) {
                color = ENEMY_HIGHLIGHT_COLOR;
            }

            std::string label(1, getRobotSymbol(robot));

            const auto iter = robotLabels.find(robot);

            if (iter != robotLabels.end()) {
                label = iter->second;
            }

            drawMapCell(
                color, label, cellWidth, cursorHere
            );

            return;
        }

        const Factory* factory =
            thisField.getFactoryAt(position);

        if (factory) {
            std::string label(1, FACTORY_SYMBOL);

            const auto iter = factoryLabels.find(factory);

            if (iter != factoryLabels.end()) {
                label = iter->second;
            }

            drawMapCell(
                FACTORY_COLOR,
                label,
                cellWidth,
                cursorHere
            );

            return;
        }
    }

    if (cursorHere) {
        drawMapCell(CURSOR_COLOR, "X", cellWidth);
        return;
    }

    if (!thisField.isExplored(position)) {
        drawMapCell(FOG_COLOR, " ", cellWidth);
        return;
    }

    const Cell& cell = thisField.getCell(position);

    if (!visible) {
        drawMapCell(
            EXPLORED_DIM_COLOR,
            cell.isPassable() ? "." : "#",
            cellWidth
        );
        return;
    }

    if (!cell.isPassable()) {
        std::string color = IMPASSABLE_CELL_COLOR;

        if (currentMode == RenderMode::HighlightImpassable) {
            color = IMPASSABLE_HIGHLIGHT_COLOR;
        }

        drawMapCell(color, "#", cellWidth);
        return;
    }

    std::string color = PASSABLE_CELL_COLOR;

    if (cell.hasStatuses()) {
        color = cell.getStatusCount() >= 2
            ? STATUSES_CELL_COLOR
            : STATUS_CELL_COLOR;

        if (currentMode == RenderMode::HighlightStatusCells) {
            color = STATUS_CELL_HIGHLIGHT_COLOR;
        }
    }

    drawMapCell(
        color,
        std::to_string(cell.getMovementCost()),
        cellWidth
    );
}

void CLIRenderer::drawLegend() const {
    std::cout << PLAYER_COLOR << "@" << RESET_COLOR << " - Игрок   ";
    std::cout << ENEMY_COLOR << "E1, E2..." << RESET_COLOR << " - Противнки   ";
    std::cout << TEAMMATE_COLOR << "T1, T2..." << RESET_COLOR << " - Союзники   ";
    std::cout << FACTORY_COLOR << "F1, F2..." << RESET_COLOR << " - Заводы\n";

    drawColoredSymbol(PASSABLE_CELL_COLOR, PASSABLE_CELL_SYMBOL);
    std::cout << "- Проходимая (цифра — цена хода)   ";
    drawColoredSymbol(IMPASSABLE_CELL_COLOR, IMPASSABLE_CELL_SYMBOL);
    std::cout << "- Непроходимая\n";

    drawColoredSymbol(STATUS_CELL_COLOR, '*');
    std::cout << "- Клетка с 1 статусом   ";
    drawColoredSymbol(STATUSES_CELL_COLOR, '*');
    std::cout << "- Клетка с 2 статусами   ";
    drawColoredSymbol(CURSOR_COLOR, 'X');
    std::cout << "- Курсор прицеливания\n";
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
}

void CLIRenderer::drawPlayerInfo() const {
    const Robot* player = thisField.getPlayer();
    if (!player) return;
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

    std::cout << "!!! Выбор способности для изучения/улучшения !!!\n\n";

    const std::vector<std::pair<Abilities, std::string>> abilityList = {
        {Abilities::AOE_Hit, "Круговой удар"},
        {Abilities::LongHit, "Дальний удар"},
        {Abilities::Heal, "Лечение"},
        {Abilities::Teleportation, "Телепортация"}
    };

    for (const auto& entry : abilityList) {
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
std::string CLIRenderer::makeHealthBar(int currentHP, int maxHP) const {
    if (maxHP <= 0) return "[----------]";

    currentHP = std::clamp(currentHP, 0, maxHP);

    const double ratio = static_cast<double>(currentHP) / maxHP;

    const int filled = static_cast<int>(ratio * HEALTH_BAR_WITDH);

    const int empty = HEALTH_BAR_WITDH - filled;

    const std::string& color = ratio > 0.6 ? HEALTH_HIGH_COLOR :
                               ratio > 0.3 ? HEALTH_MEDIUM_COLOR :
                               HEALTH_LOW_COLOR;

    return "[" + color + std::string(filled, '#') + HEALTH_EMPTY_COLOR + std::string(empty, '-') + RESET_COLOR + "]";
}

std::string CLIRenderer::makeHealthLine(const std::string& label, const std::string& color, const Point& position,
    int currentHP, int maxHP) const {
    return color + label + RESET_COLOR + " " + makeHealthBar(currentHP, maxHP) + " " + std::to_string(currentHP) +
           "/" + std::to_string(maxHP) + " HP (" + std::to_string(position.x) + ", " + std::to_string(position.y) + ")";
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
            label = "E" + std::to_string(enemyIndex++);
        } else {
            label = "T" + std::to_string(teammateIndex++);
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

        std::string label = "F" + std::to_string(factoryIndex++);
        factoryLabels.emplace(factory, label);

        panel.push_back(makeHealthLine(label, FACTORY_COLOR, visiblePosition, factory->getCurrentHP(), factory->getMaxHP()));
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