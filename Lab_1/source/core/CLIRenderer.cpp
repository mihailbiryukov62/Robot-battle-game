#include "core/CLIRenderer.hpp"
#include "core/Controller.hpp"
#include "core/PlayerController.hpp"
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

const std::string STATUS_CELL_COLOR = "\033[38;2;255;102;0m";
const std::string STATUSES_CELL_COLOR = "\033[38;2;244;164;96m";


CLIRenderer::CLIRenderer(Field& field, const std::string& message) : 
    thisField(field), 
    gameMessage(message) 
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
    drawMessage();
    std::cout << "\n";
    drawPlayerInfo();
    std::cout << "\n";
    drawPlayerStatuses();
    std::cout << "\n";
    drawPlayerAbilities();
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
            char robotSymbol = getRobotSymbol(robot);
            std::string color = getRobotColor(robot);
            drawColoredSymbol(color, robotSymbol);
            return;
        }
        
        const Factory* factory = thisField.getFactoryAt(position);
        if (factory != nullptr) {
            drawColoredSymbol(FACTORY_COLOR, FACTORY_SYMBOL);
            return;
        }

        const Cell& cell = thisField.getCell(position);
        if (cell.isPassable()) {
            if (cell.hasStatuses()) {
                std::string color = (cell.getStatusCount() >= 2)
                ? STATUSES_CELL_COLOR
                : STATUS_CELL_COLOR;
                drawColoredSymbol(color, cell.getMovementCost() + '0');
            } else {
                drawColoredSymbol(PASSABLE_CELL_COLOR, cell.getMovementCost() + '0');
            }
        } else {
            drawColoredSymbol(IMPASSABLE_CELL_COLOR, IMPASSABLE_CELL_SYMBOL);
        }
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
    drawColoredSymbol(PLAYER_COLOR, PLAYER_SYMBOL);
    std::cout << "- Игрок\n";
    drawColoredSymbol(ENEMY_COLOR, ENEMY_SYMBOL);
    std::cout << "- Противник\n";
    drawColoredSymbol(TEAMMATE_COLOR, TEAMMATE_SYMBOL);
    std::cout << "- Союзник\n";
    drawColoredSymbol(PASSABLE_CELL_COLOR, PASSABLE_CELL_SYMBOL);
    std::cout << "- Проходимая клетка\n";
    drawColoredSymbol(IMPASSABLE_CELL_COLOR, IMPASSABLE_CELL_SYMBOL);
    std::cout << "- Непроходимая клетка\n";
}

void CLIRenderer::drawHelp() {
    std::cout << "WASD - управление, Q - выход из игры\n";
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