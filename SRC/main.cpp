#include <SFML/Graphics.hpp>
#include <SFML/System/Time.hpp>
#include "RenderObjects.hpp"
#include "StructsClassesEnums.hpp"
#include "logic.hpp"
#include <cstdlib>
#include <ctime>

using sf::RenderWindow;
using sf::VideoMode;
using sf::Event;
using sf::Color;
using std::srand;
using std::time;


void GameLoop(RenderWindow& window, Event& event, Snake& snake, GameTime& gameTime, UI& ui, GameState& gameState)
{
    switch (gameState) 
    {
        case GameState::Playing:
            DrawScreenGrid(window);
            snake.LoadTexturesOfSnake();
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
            ui.UiWhileInHomeScreen.LoadScoreFont();
            ui.UiWhileInHomeScreen.LoadSnakeMascotTextureFromDisk();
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
    while (window.isOpen())
    {
        Event event;
        while (window.pollEvent(event))
        {
            if (event.type == Event::Closed) 
            {
                window.close();
            }
        }
        window.clear(Color::Black);
        GameLoop(window, event, snake, gameTime, ui, gameState);
        window.display();
    }
    return 0;
}
