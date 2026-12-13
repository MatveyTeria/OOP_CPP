#include "chesslib/BotPlayer.h"
#include "chesslib/MoveGenerator.h"
#include "chesslib/MoveValidator.h"
#include "chesslib/Move.h"
#include "chesslib/Board.h"

#include <vector>
#include <map>

namespace chesslib
{
    // Возвращает: оценку позиции в вещественном числе
    // 0.0 - равновесно
    // > 0 - преимущество белых
    // < 0 - преимущество черных
    // Записывает лучший ход в позиции в result
    double recursive_minimax(const Board& board, Move *result, int depth=0) {
        if (depth == 0)
            return 0;
        MoveGenerator generator;
        MoveValidator validator;
        auto moves = generator.generate(board);
        std::map<double, Move> move_scores;
        for (Move move: moves) {
            if (!validator.is_legal(move))
                continue;
            Board new_board = board.make_move(move);
            move_scores[recursive_minimax(new_board, nullptr, depth - 1)] = move;
        }

        Move best_move; // = ...
        if (result != nullptr) {
            *result = best_move;
        }
        return 0.0;
    }


void BotPlayer::request_move(
    const Board& board,
    MoveCallback callback
) {
    Move best_move;
    recursive_minimax(board, &best_move, depth=3);
    callback(best_move);
}

}