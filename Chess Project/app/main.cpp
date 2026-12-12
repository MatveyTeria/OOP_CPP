#include <QApplication>

#include <memory>

#include "chesslib/Game.h"
#include "chesslib/HumanPlayer.h"
#include "chesslib/BotPlayer.h"
#include "gui/ChessApplication.h"

int main(int argc, char* argv[])
{
    QApplication qt_app(argc, argv);

    auto human = std::make_unique<chesslib::HumanPlayer>();
    auto* human_ptr = human.get();

    auto bot = std::make_unique<chesslib::BotPlayer>();

    auto game = std::make_unique<chesslib::Game>(
        std::move(human),
        std::move(bot)
    );

    chesslib::ChessApplication application(
        std::move(game),
        *human_ptr
    );

    application.show();

    return qt_app.exec();
}