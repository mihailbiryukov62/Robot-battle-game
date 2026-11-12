#include "core/CLIRenderer.hpp"
#include "Controllers/Controller.hpp"
#include "Controllers/PlayerController.hpp"
#include "Items/ItemCreator.hpp"
#include <map>
#include <iostream>

constexpr char PLAYER_SYMBOL = '@';
constexpr char ENEMY_SYMBOL = 'E';
constexpr char TEAMMATE_SYMBOL = 'T';
constexpr char FACTORY_SYMBOL = 'F';

constexpr char PASSABLE_CELL_SYMBOL = '.';
constexpr char IMPASSABLE_CELL_SYMBOL = '#';

constexpr char FOG_SYMBOL = ' ';
constexpr char EXPLORED_SYMBOL = '.'; 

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


CLIRenderer::CLIRenderer(Field& field, const std::string& message) : 
    thisField(field), 
    gameMessage(message),
    currentMode(RenderMode::Normal)
    {}

void CLIRenderer::render() {
    clearScreen();

    for (size_t i = 0; i < thisField.getHeight(); ++i) {
        for (size_t j = 0; j < thisField.getWidth(); ++j) {
            drawCell(i, j);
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

void CLIRenderer::clearScreen() {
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

void CLIRenderer::drawColoredSymbol(const std::string& color, char symbol) {
    std::cout << color << symbol << " " << RESET_COLOR;
}

void CLIRenderer::drawCell(size_t y, size_t x) {
    Point position = {static_cast<int>(x), static_cast<int>(y)};

    const Robot* player = thisField.getPlayer();
    if (player) {
        auto controller = static_cast<const PlayerController*>(player->getController());
        if (controller->isTargetting() && controller->getCursorPosition() == position) {
            drawColoredSymbol(CURSOR_COLOR, 'X');
            return;
        }
    }

    if (!thisField.isExplored(position)) {
        drawColoredSymbol(FOG_COLOR, FOG_SYMBOL);
        return;
    }

    if (thisField.isVisible(position)) {
        const Robot* robot = thisField.getRobotAtPoint(position);
        if (robot) {
            std::string color = getRobotColor(robot);
            if (currentMode == RenderMode::HighlightEnemies &&
                robot->getFaction() == Faction::Enemy) {
                color = ENEMY_HIGHLIGHT_COLOR;
            }
            drawColoredSymbol(color, getRobotSymbol(robot));
            return;
        }

        const Factory* factory = thisField.getFactoryAt(position);
        if (factory != nullptr) {
            drawColoredSymbol(FACTORY_COLOR, FACTORY_SYMBOL);
            return;
        }

        const Cell& cell = thisField.getCell(position);
        if (!cell.isPassable()) {
            std::string color = IMPASSABLE_CELL_COLOR;
            if (currentMode == RenderMode::HighlightImpassable) {
                color = IMPASSABLE_HIGHLIGHT_COLOR;
            }
            drawColoredSymbol(color, IMPASSABLE_CELL_SYMBOL);
            return;
        }

        if (cell.hasStatuses()) {
            std::string color = (cell.getStatusCount() >= 2)
                ? STATUSES_CELL_COLOR
                : STATUS_CELL_COLOR;
            if (currentMode == RenderMode::HighlightStatusCells) {
                color = STATUS_CELL_HIGHLIGHT_COLOR;
            }
            drawColoredSymbol(color, cell.getMovementCost() + '0');
            return;
        }

        drawColoredSymbol(PASSABLE_CELL_COLOR, cell.getMovementCost() + '0');
        return;
    }

    Cell& cell = thisField.getCell(position);
    if (cell.isPassable()) {
        drawColoredSymbol(EXPLORED_DIM_COLOR, EXPLORED_SYMBOL);
    } else {
        drawColoredSymbol(EXPLORED_DIM_COLOR, IMPASSABLE_CELL_SYMBOL);
    }
}

void CLIRenderer::drawLegend() {
    drawColoredSymbol(PLAYER_COLOR,   PLAYER_SYMBOL);
    std::cout << "- Игрок   ";
    drawColoredSymbol(ENEMY_COLOR,    ENEMY_SYMBOL);
    std::cout << "- Противник   ";
    drawColoredSymbol(TEAMMATE_COLOR, TEAMMATE_SYMBOL);
    std::cout << "- Союзник   ";
    drawColoredSymbol(FACTORY_COLOR,  FACTORY_SYMBOL);
    std::cout << "- Завод\n";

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

void CLIRenderer::drawHelp() {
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
    std::cout << "Режим: " << modeName << "  |  WASD - ход, R - режим, Q - выход\n";
}

void CLIRenderer::drawPlayerInfo() {
    const Robot* player = thisField.getPlayer();
    if (!player) {
        throw std::runtime_error("Player robot not found in the field");
    }
    std::cout << "Игрок HP:  " << player->getCurrentHP() << "|" << player->getMaxHP() <<
    " Energy: " << player->getCurrentEnergy() << "|" << player->getMaxEnergy() <<
    " Speed: " << player->getCurrentSpeed() << "|" << player->getMaxSpeed() <<
    " Attack: " << player->getAttackPower() << "\n";
}

void CLIRenderer::drawPlayerAbilities() {
    const Robot* player = thisField.getPlayer();
    if (!player) {
        throw std::runtime_error("Player robot not found in the field");
    }

    std::cout << "Изученные способности:\n";

    std::vector<Abilities> abilities = player->getAbilities();
    for (const auto& ability : abilities) {
        auto ptr = player->getAbility(ability);
        std::cout << "(" << static_cast<int>(ability) + 1 << ") " << ptr->getName() << "  " << ptr->getCurrentState() << "\n";
    }
    std::cout << "\n";
}

void CLIRenderer::drawMessage() const {
    if (!gameMessage.empty()) {
        std::cout << gameMessage;
    }
}

void CLIRenderer::drawAbilityMenu(const Robot* robot) {
    clearScreen();
    std::cout << "!!! Выбор способности для изучения/улучшения !!!\n\n";

    std::vector<std::pair<Abilities, std::string>> abilityList = {
        {Abilities::AOE_Hit, "(1) Круговой удар"},
        {Abilities::LongHit, "(2) Дальний удар"},
        {Abilities::Heal, "(3) Лечение"},
        {Abilities::Teleportation, "(4) Телепортация"}
    };

    for (const auto& [id, title] : abilityList) {
        std::cout << title << " -- ";
        auto abilityPtr = robot->getAbility(id);
        if (abilityPtr) {
            std::cout << abilityPtr->getCurrentState();
        } else {
            std::cout << "Не изучен";
        }

        std::cout << "\n";
    }

    std::cout << "\nНажмите 1-4 для выбора способности\n";
    drawMessage();
}

void CLIRenderer::drawPlayerStatuses() {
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

void CLIRenderer::drawPlayerInventory() {
    const Robot* player = thisField.getPlayer();
    if (!player) return;

    const auto& inv = player->getInventory();
    if (inv.empty()) {
        std::cout << "Инвентарь: пуст\n";
        return;
    }

    std::cout << "Инвентарь:\n";
    for (const auto& item : inv) {
        std::cout << "  (" << item->getHotkey() << ") " << item->getName() << "\n";
    }
}