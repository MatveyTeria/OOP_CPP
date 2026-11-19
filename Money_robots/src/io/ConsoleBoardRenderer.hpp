#pragma once
#include <iosfwd>
#include <vector>
#include "Board.hpp"
#include "Robot.hpp"

class ConsoleBoardRenderer {
public:
    // Формат:
    //    ● '*' — монета
    //    ● '.' — пусто
    //    ● '0'..'9' — робот с индексом (последняя цифра)
    //    ● шапка столбцов + номера строк
    // При нескольких роботах на клетке печатается последний по индексу.
    void render(const Board& board,
                const std::vector<Robot>& robots,
                std::ostream& os) const;
};