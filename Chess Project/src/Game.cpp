#include "chesslib/Game.h"

#include <algorithm>
#include <stdexcept>

#include "chesslib/MoveValidator.h"

namespace chesslib {

Game::Game(
    std::unique_ptr<IPlayer> white_player,
    std::unique_ptr<IPlayer> black_player,
    Board initial_board
)
    : board_(std::move(initial_board)),
      players_{
          std::move(white_player),
          std::move(black_player)
      }
{
    if (!players_[0] || !players_[1]) {
        throw std::invalid_argument("Game requires two players");
    }
}

void Game::play_turn()
{
    const Color current_color = board_.side_to_move();

    IPlayer& player = *players_[color_index(current_color)];

    // Игрок получает копию текущей позиции.
    Board position = board_;

    player.request_move(
        position,
        [this](Move move)
        {
            MoveValidator validator;

            // Проверяем ход перед изменением основной позиции.
            if (!validator.is_legal(board_, move)) {
                return;
            }

            // Применяем ход.
            board_ = board_.make_move(move);

            // Уведомляем наблюдателей.
            notify_observers(move);
        }
    );
}

void Game::add_observer(
    std::shared_ptr<IGameObserver> observer
)
{
    if (!observer) {
        throw std::invalid_argument("Observer cannot be null");
    }

    // Не допускаем повторной регистрации одного наблюдателя.
    const auto it = std::find(
        observers_.begin(),
        observers_.end(),
        observer
    );

    if (it != observers_.end()) {
        return;
    }

    observers_.push_back(observer);

    // Сразу передаём наблюдателю актуальное состояние.
    observer->on_board_changed(board_, std::nullopt);
}

void Game::remove_observer(
    const std::shared_ptr<IGameObserver>& observer
)
{
    observers_.erase(
        std::remove(
            observers_.begin(),
            observers_.end(),
            observer
        ),
        observers_.end()
    );
}

void Game::notify_observers(std::optional<Move> last_move)
{
    // Копируем список, чтобы безопасно пережить изменение
    // списка наблюдателей во время уведомления.
    const auto observers = observers_;

    for (const auto& observer : observers) {
        observer->on_board_changed(board_, last_move);
    }
}

const Board& Game::board() const noexcept
{
    return board_;
}

bool Game::is_white_turn() const noexcept
{
    return board_.side_to_move() == Color::White;
}

} // namespace chesslib