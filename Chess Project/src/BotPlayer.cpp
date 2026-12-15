#include "chesslib/BotPlayer.h"

#include "chesslib/MoveGenerator.h"
#include "chesslib/MoveValidator.h"

#include <limits>
#include <stdexcept>

namespace chesslib
{

// Материальная ценность фигур.
double piece_value(PieceType type)
{
    switch (type)
    {
        case PieceType::Pawn:   return 1.0;
        case PieceType::Knight: return 3.0;
        case PieceType::Bishop: return 3.0;
        case PieceType::Rook:   return 5.0;
        case PieceType::Queen:  return 9.0;
        case PieceType::King:   return 0.0;
    }

    return 0.0;
}

// Оценка позиции:
// > 0 — преимущество белых;
// < 0 — преимущество чёрных;
// 0 — материальное равновесие.
double evaluate(const Board& board)
{
    double score = 0.0;

    for (Square square = 0; square < 64; ++square)
    {
        const uint8_t piece = board.piece_at(square);

        if (is_empty(piece))
            continue;

        const double value = piece_value(type_of(piece));

        if (color_of(piece) == Color::White)
            score += value;
        else
            score -= value;
    }

    return score;
}


// Minimax.
// depth — количество оставшихся полуходов.
// result — лучший ход в текущей позиции (может быть nullptr).
double recursive_minimax(
    const Board& board,
    Move* result,
    int depth,
    const MoveGenerator& generator,
    const MoveValidator& validator
)
{
    // Достигли глубины поиска.
    if (depth == 0)
        return evaluate(board);

    const auto moves = generator.generate(board);

    const bool maximizing =
        board.side_to_move() == Color::White;

    double best_score = maximizing
        ? -std::numeric_limits<double>::infinity()
        :  std::numeric_limits<double>::infinity();

    bool found_move = false;

    for (const Move& move : moves)
    {
        if (!validator.is_legal(board, move))
            continue;

        found_move = true;

        const Board next_board = board.make_move(move);

        const double score = recursive_minimax(
            next_board,
            nullptr,
            depth - 1,
            generator,
            validator
        );

        if (maximizing)
        {
            if (score > best_score)
            {
                best_score = score;

                if (result != nullptr)
                    *result = move;
            }
        }
        else
        {
            if (score < best_score)
            {
                best_score = score;

                if (result != nullptr)
                    *result = move;
            }
        }
    }

    // В позиции нет легальных ходов.
    if (!found_move)
        return evaluate(board);

    return best_score;
}


void BotPlayer::request_move(
    const Board& board,
    MoveCallback callback
)
{
    if (!callback)
        throw std::invalid_argument("MoveCallback is empty");

    constexpr int search_depth = 3;

    MoveGenerator generator;
    MoveValidator validator;

    Move best_move{};

    // Сначала проверяем, существует ли хотя бы один легальный ход.
    bool has_legal_move = false;

    for (const Move& move : generator.generate(board))
    {
        if (validator.is_legal(board, move))
        {
            has_legal_move = true;
            break;
        }
    }

    if (!has_legal_move)
    {
        throw std::runtime_error(
            "BotPlayer: no legal moves available"
        );
    }

    recursive_minimax(
        board,
        &best_move,
        search_depth,
        generator,
        validator
    );

    callback(best_move);
}

}