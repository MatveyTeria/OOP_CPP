#include <memory>

#include "chesslib/Game.h"
#include "chesslib/ConsolePlayer.h"
#include "chesslib/BotPlayer.h"
#include "chesslib/ConsoleObserver.h"

int main()
{
    using namespace chesslib;

    auto white = std::make_unique<ConsolePlayer>();
    auto black = std::make_unique<BotPlayer>();

    auto game = std::make_unique<Game>(
        std::move(white),
        std::move(black)
    );

    auto observer = std::make_shared<ConsoleObserver>();

    game->add_observer(observer);

    game->play_turn();

    return 0;
}