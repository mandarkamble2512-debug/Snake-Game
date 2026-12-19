#include <SFML/Graphics.hpp>
#include <SFML/System/Time.hpp>
#include "RenderObjects.hpp"
#include "StructsClassesEnums.hpp"
#include "logic.hpp"
#include <SFML/System/Vector2.hpp>
#include <SFML/Window/Mouse.hpp>
#include <cstdlib>
#include <ctime>

using sf::RenderWindow;
using sf::VideoMode;
using sf::Vector2i;
using sf::Event;
using sf::Color;
using sf::Mouse;
using std::srand;
using std::time;


void GameLoop(RenderWindow& window, Event& event, Snake& snake, GameTime& gameTime, UI& ui, Vector2i& MoucePos,GameState& gameState)
{

    ui.LoadAllTexturesOfGame();
    snake.LoadTexturesOfSnake();
    switch (gameState) 
    {
        case GameState::Playing:
            DrawScreenGrid(window);
            ui.UiWhilePlaying.LoadScoreFontAndSetIt();
            ui.UiWhilePlaying.LoadTextureFromDiskOfScoreBoard();

            snake.MoveSnakeHead(event, gameTime);
            snake.PlayAnimationForSnakeHead(gameTime);
            snake.PlayAnimationForSnakeTail(gameTime);
            snake.DrawSnake(window);

            ui.UiWhilePlaying.ChangeScore(snake);
            ui.UiWhilePlaying.MoveScoreBoardInTheScreenAndDrawThem(window, snake);
            ui.UiWhilePlaying.RefreshClock();
            break;
        case GameState::HomeScreen:
            DrawScreenGrid(window);
            ui.UiWhileInHomeScreen.LoadTitleScreenFromDiskAndSetIt();
            ui.UiWhileInHomeScreen.LoadScoreFontAndSetIt();
            ui.UiWhileInHomeScreen.LoadSnakeMascotTextureFromDiskAndSetIt();
            ui.UiWhileInHomeScreen.IsPlayButtonClicked(event, MoucePos, gameState);
            ui.UiWhileInHomeScreen.DrawTheHomeScreen(window);
    }

}

int main()
{
    srand(time(NULL));
    RenderWindow window(VideoMode(640, 640), "Swift Snake");
    UI ui;
    Snake snake;
    GameTime gameTime;
    GameState gameState = GameState::HomeScreen;
    Vector2i MousePos = Mouse::getPosition();
    while (window.isOpen())
    {
        Event event;
        MousePos = Mouse::getPosition();
        while (window.pollEvent(event))
        {
            if (event.type == Event::Closed) 
            {
                window.close();
            }
        }
        window.clear(Color::Black);
        GameLoop(window, event, snake, gameTime, ui, MousePos,gameState);
        window.display();
    }
    return 0;
}
