#pragma once
#include <SFML/Graphics.hpp>
#include <SFML/Graphics/Color.hpp>
#include <SFML/Graphics/Font.hpp>
#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Graphics/Shape.hpp>
#include <SFML/Graphics/Text.hpp>
#include <SFML/Graphics/Texture.hpp>
#include <SFML/System/Clock.hpp>
#include <SFML/System/Time.hpp>
#include <SFML/System/Vector2.hpp>
#include <SFML/Window/Event.hpp>
#include <SFML/Window/Joystick.hpp>
#include <SFML/Window/Mouse.hpp>
#include <iostream>
#include <string>
#include <vector>
#include <filesystem>
#include <array>
#include "logic.hpp"

using sf::RenderWindow;
using sf::RectangleShape;
using sf::Vector2f;
using sf::Vector2i;
using sf::Color;
using sf::Texture;
using sf::Text;
using sf::Event;
using sf::Clock;
using sf::Time;
using sf::microseconds;
using sf::seconds;
using sf::Font;
using sf::Mouse;
using std::cout;
using std::vector;
using std::string;
using std::array;
using std::move;
using std::filesystem::exists;
using std::filesystem::is_directory;
using std::filesystem::directory_iterator;
using std::rand;
using std::to_string;

enum class GameState 
{
    Playing,
    HomeScreen,
};

struct LightGreenSqure
{
    RectangleShape GreenSqure;

    LightGreenSqure (Vector2f Pos)
    {
        GreenSqure.setSize(Vector2f(32,32));
        GreenSqure.setFillColor(Color(170, 215, 81));
        GreenSqure.setPosition(Pos);
    }
};

struct DarkGreenSqure
{
    RectangleShape GreenSqure;
    DarkGreenSqure (Vector2f Pos)
    {
        GreenSqure.setSize(Vector2f(32, 32));
        GreenSqure.setFillColor(Color(162, 209, 73));
        GreenSqure.setPosition(Pos);
    }
};

struct GameTime 
{
    Clock ClockForMovement;
    Clock ClockForAnimationOfSnakeHeadLeaving;
    Clock ClockForAnimtaionOfSnakeHeadEntering;
    Clock ClockForAnimationOfSnakeTailEntring;
    Clock ClockForAnimationOfSnakeTailLeaving;

    Time FixedTimeForNextFrameInSnakeHeadEntering = microseconds(7575); // 7812.5
    Time FixedTimeForNextFrameInSnakeHeadLeaving = microseconds(7575);  // 15625
    Time FixedTimeForNextFrameInSnakeTailEntering = microseconds(8064); // 8064.5161290322585 
    Time FixedTimeForNextFrameInSnakeTailLeaving = microseconds(7812); // 7812.5
    Time FixedTimeForNextMovement = microseconds(250000);

    Time TimeNow;
    Time OldTimeNow;
    
    void RestartAllClocks ()
    {
        ClockForAnimtaionOfSnakeHeadEntering.restart();
        ClockForAnimationOfSnakeHeadLeaving.restart();
        ClockForAnimationOfSnakeTailEntring.restart();
        ClockForAnimationOfSnakeTailLeaving.restart();
        ClockForMovement.restart();
    }

    bool HasXMiliscondsPassed (Clock& clock, Time& NextTriggerTime)
    {
        TimeNow = clock.getElapsedTime();
        if (NextTriggerTime.asMicroseconds() <= TimeNow.asMicroseconds())
        {
            // NextTriggerTime += microseconds(Interval.asMicroseconds());
            if (TimeNow != microseconds(0)) 
            {
                OldTimeNow = TimeNow;
            }
            return true;
        }
        return false;
    }
};

struct SnakeBody 
{
    RectangleShape Body;
    short CurrentDirection = 0;

    SnakeBody ()
    {
        Body.setSize(Vector2f(32, 32));
        Body.setOrigin(Vector2f(32, 32));
        Body.setFillColor(Color(72, 118, 236));
    }

    void SetTexture (Texture& texture)
    {
        Body.setTexture(&texture);
    }

    void DrawBody (RenderWindow& window)
    {
        window.draw(Body);
    }
};

struct Snake
{
    bool HasSnakeHeadLeavingTexturesLoaded = false;
    bool HasSnakeHeadEnteringTextureLoaded  = false;
    bool HasSnakeTailLeavingTextureLoaded = false;
    bool HasSnakeTailEnteringTextureLoaded = false;
    bool HasSnakeFoodTextureLoaded = false;
    bool HasSnakeBodyTextureLoaded = false; 
    bool HasSnakeFoodEaten = true;
    short CurrentTextureIndexOfSnakeHeadLeavingBoxAnimation = 0;
    short CurrentTextureIndexOfSnakeHeadEnteringBoxAnimation = 0;
    short CurrentSnakelenth = 0;
    short CurrentDirectionSnakeIsGoing = 0;
    short DirectionOfSnakeBackHead = CurrentDirectionSnakeIsGoing;
    short CurrentDirectionSnakeTailIsGoing = 0;
    short CurrentDirectionSnakeBackTailIsGoing = 0;
    short CurrentScore = 0; 
    /*
        0 denotes towards X
        1 denotes towards -Y
        2 denotes towards -X
        3 denotes towards Y
    */
    RectangleShape SnakeHead;
    RectangleShape SnakeBackHead;
    RectangleShape SnakeTail;
    RectangleShape SnakeBackTail;
    RectangleShape SnakeFood;
    RectangleShape SnakeBody;
    Texture SnakeFoodTexture;
    Texture SnakeDeathHeadTexture;
    Texture SnakeBodyTexture;
    array<Vector2f, 396> SnakeBodyPosition;
    array<short, 396> SnakeBodyAngle;
    array<Texture, 16> SnakeTextureOfSnakeHeadLeaving;
    array<Texture, 34> SnakeTextureOfSnakeHeadEntering;
    array<Texture, 32> SnakeTextureOfSnakeTailLeaving;
    array<Texture, 31> SnakeTextureOfSnakeTailEntering;

    Snake ()
    {
        SnakeHead.setSize(Vector2f(32,32));
        SnakeHead.setFillColor(Color(72, 118, 236));
        SnakeHead.setPosition(Vector2f(16, 16));
        SnakeHead.setOrigin(Vector2f(16, 16));

        SnakeBackHead.setSize(Vector2f(32, 32));
        SnakeBackHead.setFillColor(Color(72, 118, 236));
        SnakeBackHead.setOrigin(16, 16);
        SnakeBackHead.setPosition(Vector2f(16, 16));

        SnakeTail.setSize(Vector2f(32, 32));
        SnakeTail.setFillColor(Color(72, 118, 236));
        SnakeTail.setOrigin(Vector2f(16, 16));
        SnakeTail.setPosition(Vector2f(16, 16));

        SnakeBackTail.setSize(Vector2f(32, 32));
        SnakeBackTail.setFillColor(Color(72, 118, 236));
        SnakeBackTail.setOrigin(Vector2f(16, 16));
        SnakeBackTail.setPosition(Vector2f(16, 16));

        SnakeFood.setSize(Vector2f(32, 32));
        SnakeFood.setFillColor(Color(255, 0, 0));
        SnakeFood.setOrigin(Vector2f(16, 16));
        SnakeFood.setPosition(Vector2f(16, 16));

        SnakeBody.setSize(Vector2f(32, 32));
        SnakeBody.setFillColor(Color(72, 118, 236));
        SnakeBody.setOrigin(Vector2f(16, 16));
        SnakeBody.setPosition(Vector2f(0, 0));
    }
    
    void DrawSnake(RenderWindow& window)
    {
        window.draw(SnakeBackTail);
        window.draw(SnakeTail);

        for (short i = 0; i < CurrentSnakelenth; i++)
        {
            SnakeBody.setPosition(SnakeBodyPosition[i]);
            SnakeBody.setRotation(SnakeBodyAngle[i]);
            window.draw(SnakeBody);
        }

        window.draw(SnakeFood);
        window.draw(SnakeHead);
        window.draw(SnakeBackHead);
    }

    void LoadTextureFromDiskOfSnakeFood ()
    {
        if (!HasSnakeFoodTextureLoaded) 
        {
            if (!HasSnakeFoodTextureLoaded)
            {
                if (!SnakeFoodTexture.loadFromFile("./Assets/Animation/Heart/pixil-frame-0.png"))
                {
                    cout << "Snake Food Texture Could Not Be Loaded\n";
                }
                else 
                {
                    cout << "Snake Food Texture Loaded\n";
                    SnakeFood.setTexture(&SnakeFoodTexture);
                    HasSnakeFoodTextureLoaded = true;
                }
            }
        }
    }

    void LoadTextureFromDiskOfSnakeHeadEnteringaAnimation ()
    {
        if (!HasSnakeHeadEnteringTextureLoaded)
        {
            string SpriteLocation[33] = 
            {
                "./Assets/Animation/Snake-Head-Entering-Box/pixil-frame-0.png",
                "./Assets/Animation/Snake-Head-Entering-Box/pixil-frame-1.png",
                "./Assets/Animation/Snake-Head-Entering-Box/pixil-frame-2.png",
                "./Assets/Animation/Snake-Head-Entering-Box/pixil-frame-3.png",
                "./Assets/Animation/Snake-Head-Entering-Box/pixil-frame-4.png",
                "./Assets/Animation/Snake-Head-Entering-Box/pixil-frame-5.png",
                "./Assets/Animation/Snake-Head-Entering-Box/pixil-frame-6.png",
                "./Assets/Animation/Snake-Head-Entering-Box/pixil-frame-7.png",
                "./Assets/Animation/Snake-Head-Entering-Box/pixil-frame-8.png",
                "./Assets/Animation/Snake-Head-Entering-Box/pixil-frame-9.png",
                "./Assets/Animation/Snake-Head-Entering-Box/pixil-frame-10.png",
                "./Assets/Animation/Snake-Head-Entering-Box/pixil-frame-11.png",
                "./Assets/Animation/Snake-Head-Entering-Box/pixil-frame-12.png",
                "./Assets/Animation/Snake-Head-Entering-Box/pixil-frame-13.png",
                "./Assets/Animation/Snake-Head-Entering-Box/pixil-frame-14.png",
                "./Assets/Animation/Snake-Head-Entering-Box/pixil-frame-15.png",
                "./Assets/Animation/Snake-Head-Entering-Box/pixil-frame-16.png",
                "./Assets/Animation/Snake-Head-Entering-Box/pixil-frame-17.png",
                "./Assets/Animation/Snake-Head-Entering-Box/pixil-frame-18.png",
                "./Assets/Animation/Snake-Head-Entering-Box/pixil-frame-19.png",
                "./Assets/Animation/Snake-Head-Entering-Box/pixil-frame-20.png",
                "./Assets/Animation/Snake-Head-Entering-Box/pixil-frame-21.png",
                "./Assets/Animation/Snake-Head-Entering-Box/pixil-frame-22.png",
                "./Assets/Animation/Snake-Head-Entering-Box/pixil-frame-23.png",
                "./Assets/Animation/Snake-Head-Entering-Box/pixil-frame-24.png",
                "./Assets/Animation/Snake-Head-Entering-Box/pixil-frame-25.png",
                "./Assets/Animation/Snake-Head-Entering-Box/pixil-frame-26.png",
                "./Assets/Animation/Snake-Head-Entering-Box/pixil-frame-27.png",
                "./Assets/Animation/Snake-Head-Entering-Box/pixil-frame-28.png",
                "./Assets/Animation/Snake-Head-Entering-Box/pixil-frame-29.png",
                "./Assets/Animation/Snake-Head-Entering-Box/pixil-frame-30.png",
                "./Assets/Animation/Snake-Head-Entering-Box/pixil-frame-31.png",
                "./Assets/Animation/Snake-Head-Entering-Box/pixil-frame-32.png",
            }; // ./Assets/Animation/Snake-Head-Entering-Box

            for (short i = 0; i < 33; i++) 
            {
                if (!SnakeTextureOfSnakeHeadEntering[i].loadFromFile(SpriteLocation[i])) 
                {
                    cout << SpriteLocation[i] << " Cannot be loaded properly \n";
                    return;
                }
                else 
                {
                    cout << SpriteLocation[i] << " Is loaded properly \n";
                }
            }
            HasSnakeHeadEnteringTextureLoaded = true;
        }
        return;
    }

    void LoadTextureFromDiskOfSnakeHeadLeavingAnimation ()
    {
        if (!HasSnakeHeadLeavingTexturesLoaded)
        {
            string SpriteLocation[16] = 
            {
                "./Assets/Animation/Snake-Head-Leaving-Box/pixil-frame-0.png",
                "./Assets/Animation/Snake-Head-Leaving-Box/pixil-frame-1.png",
                "./Assets/Animation/Snake-Head-Leaving-Box/pixil-frame-2.png",
                "./Assets/Animation/Snake-Head-Leaving-Box/pixil-frame-3.png",
                "./Assets/Animation/Snake-Head-Leaving-Box/pixil-frame-4.png",
                "./Assets/Animation/Snake-Head-Leaving-Box/pixil-frame-5.png",
                "./Assets/Animation/Snake-Head-Leaving-Box/pixil-frame-6.png",
                "./Assets/Animation/Snake-Head-Leaving-Box/pixil-frame-7.png",
                "./Assets/Animation/Snake-Head-Leaving-Box/pixil-frame-8.png",
                "./Assets/Animation/Snake-Head-Leaving-Box/pixil-frame-9.png",
                "./Assets/Animation/Snake-Head-Leaving-Box/pixil-frame-10.png",
                "./Assets/Animation/Snake-Head-Leaving-Box/pixil-frame-11.png",
                "./Assets/Animation/Snake-Head-Leaving-Box/pixil-frame-12.png",
                "./Assets/Animation/Snake-Head-Leaving-Box/pixil-frame-13.png",
                "./Assets/Animation/Snake-Head-Leaving-Box/pixil-frame-14.png",
                "./Assets/Animation/Snake-Head-Leaving-Box/pixil-frame-15.png",
            }; // ./Assets/Animation/Snake-Head-Leaving-Box
            Texture TempTexture;
            short CurrentTextureLodedNumber = 0;

            for (int i = 0; i < 16; i++)
            {
                if (!SnakeTextureOfSnakeHeadLeaving[i].loadFromFile(SpriteLocation[i]))
                {
                    cout << SpriteLocation[i] << " Cannot be loaded properly \n";    
                    return;
                }
                else
                {
                    cout << SpriteLocation[i] << " Is loaded properly \n";
                }
            }

            HasSnakeHeadLeavingTexturesLoaded = true;
        }
        return;
    }

    void LoadTextureFromDiskOfSnakeTailLeavingAnimation ()
    {
        if (!HasSnakeTailLeavingTextureLoaded)
        {
            string SpriteLocation[32] =
            {
                "./Assets/Animation/Snake-Tail-Leaving-The-Box/pixil-frame-0.png",
                "./Assets/Animation/Snake-Tail-Leaving-The-Box/pixil-frame-1.png",
                "./Assets/Animation/Snake-Tail-Leaving-The-Box/pixil-frame-2.png",
                "./Assets/Animation/Snake-Tail-Leaving-The-Box/pixil-frame-3.png",
                "./Assets/Animation/Snake-Tail-Leaving-The-Box/pixil-frame-4.png",
                "./Assets/Animation/Snake-Tail-Leaving-The-Box/pixil-frame-5.png",
                "./Assets/Animation/Snake-Tail-Leaving-The-Box/pixil-frame-6.png",
                "./Assets/Animation/Snake-Tail-Leaving-The-Box/pixil-frame-7.png",
                "./Assets/Animation/Snake-Tail-Leaving-The-Box/pixil-frame-8.png",
                "./Assets/Animation/Snake-Tail-Leaving-The-Box/pixil-frame-9.png",
                "./Assets/Animation/Snake-Tail-Leaving-The-Box/pixil-frame-10.png",
                "./Assets/Animation/Snake-Tail-Leaving-The-Box/pixil-frame-11.png",
                "./Assets/Animation/Snake-Tail-Leaving-The-Box/pixil-frame-12.png",
                "./Assets/Animation/Snake-Tail-Leaving-The-Box/pixil-frame-13.png",
                "./Assets/Animation/Snake-Tail-Leaving-The-Box/pixil-frame-14.png",
                "./Assets/Animation/Snake-Tail-Leaving-The-Box/pixil-frame-15.png",
                "./Assets/Animation/Snake-Tail-Leaving-The-Box/pixil-frame-16.png",
                "./Assets/Animation/Snake-Tail-Leaving-The-Box/pixil-frame-17.png",
                "./Assets/Animation/Snake-Tail-Leaving-The-Box/pixil-frame-18.png",
                "./Assets/Animation/Snake-Tail-Leaving-The-Box/pixil-frame-19.png",
                "./Assets/Animation/Snake-Tail-Leaving-The-Box/pixil-frame-20.png",
                "./Assets/Animation/Snake-Tail-Leaving-The-Box/pixil-frame-21.png",
                "./Assets/Animation/Snake-Tail-Leaving-The-Box/pixil-frame-22.png",
                "./Assets/Animation/Snake-Tail-Leaving-The-Box/pixil-frame-23.png",
                "./Assets/Animation/Snake-Tail-Leaving-The-Box/pixil-frame-24.png",
                "./Assets/Animation/Snake-Tail-Leaving-The-Box/pixil-frame-25.png",
                "./Assets/Animation/Snake-Tail-Leaving-The-Box/pixil-frame-26.png",
                "./Assets/Animation/Snake-Tail-Leaving-The-Box/pixil-frame-27.png",
                "./Assets/Animation/Snake-Tail-Leaving-The-Box/pixil-frame-28.png",
                "./Assets/Animation/Snake-Tail-Leaving-The-Box/pixil-frame-29.png",
                "./Assets/Animation/Snake-Tail-Leaving-The-Box/pixil-frame-30.png",
                "./Assets/Animation/Snake-Tail-Leaving-The-Box/pixil-frame-31.png"
            }; // ./Assets/Animation/Snake-Tail-Leaving-The-Box

            for (short i = 0; i < 32; i++) 
            {
                if (!SnakeTextureOfSnakeTailLeaving[i].loadFromFile(SpriteLocation[i])) 
                {
                    cout << SpriteLocation[i] << " Cannot be loaded properly \n";
                    return;
                }
                else
                {
                    cout << SpriteLocation[i] << " Is loaded properly \n";
                }
            }
            HasSnakeTailLeavingTextureLoaded = true;
        }
        return;
    }

    void LoadTextureFromDiskOfSnakeTailEnteringAnimation ()
    {
        if (!HasSnakeTailEnteringTextureLoaded) 
        {
            string SpriteLocation[31] =
            {
                "./Assets/Animation/Snake-Tail-Entering-The-Box/pixil-frame-0.png",
                "./Assets/Animation/Snake-Tail-Entering-The-Box/pixil-frame-1.png",
                "./Assets/Animation/Snake-Tail-Entering-The-Box/pixil-frame-2.png",
                "./Assets/Animation/Snake-Tail-Entering-The-Box/pixil-frame-3.png",
                "./Assets/Animation/Snake-Tail-Entering-The-Box/pixil-frame-4.png",
                "./Assets/Animation/Snake-Tail-Entering-The-Box/pixil-frame-5.png",
                "./Assets/Animation/Snake-Tail-Entering-The-Box/pixil-frame-6.png",
                "./Assets/Animation/Snake-Tail-Entering-The-Box/pixil-frame-7.png",
                "./Assets/Animation/Snake-Tail-Entering-The-Box/pixil-frame-8.png",
                "./Assets/Animation/Snake-Tail-Entering-The-Box/pixil-frame-9.png",
                "./Assets/Animation/Snake-Tail-Entering-The-Box/pixil-frame-10.png",
                "./Assets/Animation/Snake-Tail-Entering-The-Box/pixil-frame-11.png",
                "./Assets/Animation/Snake-Tail-Entering-The-Box/pixil-frame-12.png",
                "./Assets/Animation/Snake-Tail-Entering-The-Box/pixil-frame-13.png",
                "./Assets/Animation/Snake-Tail-Entering-The-Box/pixil-frame-14.png",
                "./Assets/Animation/Snake-Tail-Entering-The-Box/pixil-frame-15.png",
                "./Assets/Animation/Snake-Tail-Entering-The-Box/pixil-frame-16.png",
                "./Assets/Animation/Snake-Tail-Entering-The-Box/pixil-frame-17.png",
                "./Assets/Animation/Snake-Tail-Entering-The-Box/pixil-frame-18.png",
                "./Assets/Animation/Snake-Tail-Entering-The-Box/pixil-frame-19.png",
                "./Assets/Animation/Snake-Tail-Entering-The-Box/pixil-frame-20.png",
                "./Assets/Animation/Snake-Tail-Entering-The-Box/pixil-frame-21.png",
                "./Assets/Animation/Snake-Tail-Entering-The-Box/pixil-frame-22.png",
                "./Assets/Animation/Snake-Tail-Entering-The-Box/pixil-frame-23.png",
                "./Assets/Animation/Snake-Tail-Entering-The-Box/pixil-frame-24.png",
                "./Assets/Animation/Snake-Tail-Entering-The-Box/pixil-frame-25.png",
                "./Assets/Animation/Snake-Tail-Entering-The-Box/pixil-frame-26.png",
                "./Assets/Animation/Snake-Tail-Entering-The-Box/pixil-frame-27.png",
                "./Assets/Animation/Snake-Tail-Entering-The-Box/pixil-frame-28.png",
                "./Assets/Animation/Snake-Tail-Entering-The-Box/pixil-frame-29.png",
                "./Assets/Animation/Snake-Tail-Entering-The-Box/pixil-frame-30.png"
            }; // ./Assets/Animation/Snake-Tail-Entering-The-Box

            for (short i = 0; i < 31; i++) 
            {
                if (!SnakeTextureOfSnakeTailEntering[i].loadFromFile(SpriteLocation[i])) 
                {
                    cout << SpriteLocation[i] << " Cannot be loaded properly \n";
                    return;
                }
                else
                {
                    cout << SpriteLocation[i] << " Is loaded properly \n";
                }
            }
            HasSnakeTailEnteringTextureLoaded = true;
        }
    }

    void LoadTextureFromDiskOfSnakeBodyAndSetIt ()
    {
        if (!HasSnakeBodyTextureLoaded) 
        {
            if (!SnakeBodyTexture.loadFromFile("./Assets/Animation/SnakeBody.png")) 
            {
                cout << "Texture from ./Assets/Animation/SnakeBody.png is not loaded properly\n";
                return;
            }
            else 
            {

                cout << "Texture from ./Assets/Animation/SnakeBody.png is loaded properly\n";
                HasSnakeBodyTextureLoaded = true;
                SnakeBody.setTexture(&SnakeBodyTexture);
            }
            return;
        }
    }

    void LoadTexturesOfSnake ()
    {
        LoadTextureFromDiskOfSnakeHeadEnteringaAnimation();
        LoadTextureFromDiskOfSnakeHeadLeavingAnimation();
        LoadTextureFromDiskOfSnakeTailLeavingAnimation();
        LoadTextureFromDiskOfSnakeTailEnteringAnimation();
        LoadTextureFromDiskOfSnakeFood();
        LoadTextureFromDiskOfSnakeBodyAndSetIt();
    }

    void PlayAnimationForSnakeHead (GameTime& gameTime)
    {
        long long elapsedUs = gameTime.ClockForAnimtaionOfSnakeHeadEntering.getElapsedTime().asMicroseconds();
        long long frameUs   = gameTime.FixedTimeForNextFrameInSnakeHeadEntering.asMicroseconds();

        long long frame = elapsedUs / frameUs;

        short enteringFrame = static_cast<short>(frame > 32 ? 32 : frame);
        SnakeHead.setTexture(&SnakeTextureOfSnakeHeadEntering.at(enteringFrame));

        short leavingFrame = static_cast<short>(frame > 15 ? 15 : frame);
        SnakeBackHead.setTexture(&SnakeTextureOfSnakeHeadLeaving.at(leavingFrame));
    }

    void PlayAnimationForSnakeTail (GameTime& gameTime)
    {
        long long ElapsedUs = gameTime.ClockForAnimationOfSnakeTailEntring.getElapsedTime().asMicroseconds();
        long long FrameUs = gameTime.FixedTimeForNextFrameInSnakeTailEntering.asMicroseconds();

        long long Frame = ElapsedUs / FrameUs;

        short EnteringFrame = static_cast<short>(Frame > 30 ? 30 : Frame);
        SnakeTail.setTexture(&SnakeTextureOfSnakeTailEntering.at(EnteringFrame));

        short LeavingFrame = static_cast<short>(Frame > 31 ? 31 : Frame);
        SnakeBackTail.setTexture(&SnakeTextureOfSnakeTailLeaving.at(LeavingFrame));
    }

    void FixSnakeRotation ()
    {
        switch (CurrentDirectionSnakeIsGoing)
        {
            case 0:
                SnakeHead.setRotation(-90);
                break;
            
            case 1:
                SnakeHead.setRotation(180);
                break;
            
            case 2:
                SnakeHead.setRotation(-270);
                break;

            case 3:
                SnakeHead.setRotation(0);
               break;

            default:
                break;
        }

        switch (DirectionOfSnakeBackHead) 
        {
            case 0:
                SnakeBackHead.setRotation(-90);
                break;
            
            case 1:
                SnakeBackHead.setRotation(180);
                break;
            
            case 2:
                SnakeBackHead.setRotation(-270);
                break;

            case 3:
                   SnakeBackHead.setRotation(0);
                break;

            default:
                break;      
        }

        short PrivouSnakeBodydirection = SnakeBodyAngle[CurrentSnakelenth];
        short PrivousSnakTailDirection = PrivouSnakeBodydirection;
        SnakeTail.setRotation(PrivouSnakeBodydirection);
        SnakeBackTail.setRotation(PrivousSnakTailDirection);
    }

    short DirectionChanger (Event& event, GameTime& gameTime)
    {
        DirectionOfSnakeBackHead = CurrentDirectionSnakeIsGoing;
        if (IsKeyPressed(event ,Keyboard::W) || IsKeyPressed(event, Keyboard::Up))
        {
            if (CurrentDirectionSnakeIsGoing != 3) 
            {
                CurrentDirectionSnakeIsGoing = 1;
            }
        }
        else if (IsKeyPressed(event, Keyboard::A) || IsKeyPressed(event, Keyboard::Left))
        {
            if (CurrentDirectionSnakeIsGoing != 0) 
            {
                CurrentDirectionSnakeIsGoing = 2;
            }
        }
        else if (IsKeyPressed(event, Keyboard::S) || IsKeyPressed(event, Keyboard::Down))
        {
            if (CurrentDirectionSnakeIsGoing != 1) 
            {
                CurrentDirectionSnakeIsGoing = 3;
            }
        }
        else if (IsKeyPressed(event, Keyboard::D) || IsKeyPressed(event, Keyboard::Right))
        {
            if (CurrentDirectionSnakeIsGoing != 2) 
            {
                CurrentDirectionSnakeIsGoing = 0;
            }
        }
        return CurrentDirectionSnakeIsGoing;
    }

    void MoveSnakeHead (Event& event, GameTime& gameTime)
    {
        CurrentDirectionSnakeIsGoing = DirectionChanger(event, gameTime);
        if (gameTime.HasXMiliscondsPassed(gameTime.ClockForMovement, gameTime.FixedTimeForNextMovement))
        {
            Vector2f PrivousPos = SnakeHead.getPosition();
            Vector2f Pos = PrivousPos;
            array<Vector2f, 396> SnakeBodyPosCopy = SnakeBodyPosition;
            array<short, 396> SnakeBodyAngleCopy = SnakeBodyAngle;
            Vector2f SnakeBackHeadPrivousPos = SnakeBackHead.getPosition();
            Vector2f SnakeTailePrivousPos = SnakeTail.getPosition();
            short SnakeBackHeadPrivousAngle = SnakeBackHead.getRotation();
            short CurrentVector2fsSet = 1;

            switch (CurrentDirectionSnakeIsGoing)
            {
                case 0: Pos.x += 32; break;
                case 1: Pos.y -= 32; break;
                case 2: Pos.x -= 32; break;
                case 3: Pos.y += 32; break;
            }

            if (Pos.x >= 640) Pos.x = 608 + 16;
            if (Pos.x < 0)    Pos.x = 16;
            if (Pos.y >= 640) Pos.y = 608 + 16;
            if (Pos.y < 0)    Pos.y = 16;

            if (Pos == PrivousPos)
            {
                gameTime.ClockForMovement.restart();
                return;
            }

            for (short i = 1; i <= 395; i++) 
            {
                SnakeBodyPosition[i] = SnakeBodyPosCopy[i-1];
            }

            for (short i = 1; i <= 395; i++)
            {
                SnakeBodyAngle[i] = SnakeBodyAngleCopy[i-1];
            }
            SnakeBodyPosition[0] = SnakeBackHeadPrivousPos;
            SnakeBodyAngle[0] = SnakeBackHeadPrivousAngle;

            SnakeTail.setPosition(SnakeBodyPosition[CurrentSnakelenth]);
            SnakeBackTail.setPosition(SnakeTailePrivousPos);

            SnakeHead.setPosition(Pos);
            SnakeBackHead.setPosition(PrivousPos);

            FixSnakeRotation();

            gameTime.RestartAllClocks();
            HasFoodEaten();
        }
    }

    void AddToSnakeBody ()
    {
        SnakeBodyPosition[CurrentSnakelenth + 1] = SnakeBodyPosition[CurrentSnakelenth]; 
        CurrentSnakelenth++;
    }

    void SpawnSnakeFood ()
    {
        if (HasSnakeFoodEaten) 
        {
            short RandomXCord = rand() % 20;
            short RandomYCord = rand() % 20;
            Vector2f NextPos = Vector2f (RandomXCord + 16, RandomYCord + 16);
            // while (!(SnakeHead.getPosition() == NextPos && SnakeBackHead.getPosition() == NextPos)) 
            // {
            //     SnakeFood.setPosition(NextPos);
            //     HasSnakeFoodEaten = false;
            // }
            if (SnakeHead.getPosition() != Vector2f((RandomXCord * 32) + 16, (RandomYCord * 32) + 16) && SnakeBackHead.getPosition() != Vector2f((RandomXCord * 32) + 16, (RandomYCord * 32) + 16)) 
            {
                SnakeFood.setPosition(Vector2f((RandomXCord * 32) + 16, (RandomYCord * 32) + 16));
                HasSnakeFoodEaten = false;
            }
        }
    }

    void HasFoodEaten ()
    {
        if (SnakeBackHead.getPosition() == SnakeFood.getPosition())
        {
            HasSnakeFoodEaten = true;
            SpawnSnakeFood();
            CurrentScore++;
            AddToSnakeBody();
        }
    }
};

struct UIWhileInHomeScreen 
{
    bool HasFontLoaded          = false;
    bool HasTitleScreenLoaded   = false;
    bool HasSnakeMascotLoaded   = false;
    bool HasButtonTextureLoaded = false;
    RectangleShape TitleScreenShape;
    RectangleShape SnakeMascot;
    Texture TitleScreenTexture;
    Texture SnakeMascotTecture;
    Font font;
    Text PlayText;

    UIWhileInHomeScreen ()
    {
        TitleScreenShape.setSize(Vector2f(560, 190));
        TitleScreenShape.setOrigin(Vector2f(280, 95));
        TitleScreenShape.setPosition(320, 127);    
        
        SnakeMascot.setSize(Vector2f(576, 33));
        SnakeMascot.setOrigin(Vector2f(288, 16.5));
        SnakeMascot.setPosition(Vector2f(320 ,256));

        PlayText.setString("Click anywhere to Play");
        PlayText.setCharacterSize(51);
        PlayText.setPosition(Vector2f(0.5, 320));
        PlayText.setFillColor(Color(28, 49, 97));
    }

    void LoadScoreFontAndSetIt ()
    {
        if (!HasFontLoaded)
        {
            if (!font.loadFromFile("./Assets/UI/HomeVideo.ttf"))
            {
                cout << "Score Font Could Not Load Properly\n";
            }
            else 
            {
                cout << "Score Font Was Loded Properly\n";
                HasFontLoaded = true;
                PlayText.setFont(font);
            }
        }
    }

    void LoadTitleScreenFromDiskAndSetIt ()
    {
        if (!HasTitleScreenLoaded)
        {
            if (!TitleScreenTexture.loadFromFile("./Assets/UI/TitleScreen.png")) 
            {
                cout << "TitleScreen Could not be loaded properly\n";
            }
            else 
            {
                cout << "TitleScreen was loaded properly\n";
                HasTitleScreenLoaded = true;
                TitleScreenShape.setTexture(&TitleScreenTexture);
            }
        }
    }

    void LoadSnakeMascotTextureFromDiskAndSetIt ()
    {
        if (!HasSnakeMascotLoaded) 
        {
            if (!SnakeMascotTecture.loadFromFile("./Assets/UI/Full-Snake-Body.png")) 
            {
                cout << "Full-Snake-Body Could not be loaded properly\n";
            }
            else 
            {
                cout << "Full-Snake-Body was loaded properly\n";
                HasSnakeMascotLoaded = true;
                SnakeMascot.setTexture(&SnakeMascotTecture);
            }
        }
    }

    void IsPlayButtonClicked (Event& event, Vector2i& MousePos, GameState& gameState)
    {
        if (Mouse::isButtonPressed(Mouse::Left)) 
        {
                gameState = GameState::Playing;            
        }
    }

    void LoadAllTextures ()
    {
        LoadScoreFontAndSetIt();
        LoadSnakeMascotTextureFromDiskAndSetIt();
        LoadTitleScreenFromDiskAndSetIt();
    }

    void DrawTheHomeScreen (RenderWindow& window)
    {
        window.draw(TitleScreenShape);
        window.draw(SnakeMascot);
        window.draw(PlayText);
    }
};

struct UIWhilePlaying 
{
    bool HasScoreBoardTextureLoaded = false;
    bool HasScoreFontLoded = false;
    RectangleShape ScoreBoard;
    Texture ScoreBoardTexture;
    Text Score;
    Font ScoreFont;
    Clock ClockForScoreBoard;

    UIWhilePlaying () 
    {
        ScoreBoard.setSize(Vector2f(96, 32));
        ScoreBoard.setOrigin(Vector2f(48, 16));
        ScoreBoard.setPosition(Vector2f(48, 16));

        Score.setPosition(Vector2f(0, -5));
        Score.setStyle(sf::Text::Bold);

        ClockForScoreBoard.restart();
    }

    void ChangeScore (Snake& snake)
    {
        Score.setString(to_string(snake.CurrentScore));
    }

    void RefreshClock ()
    {
        if (ClockForScoreBoard.getElapsedTime() >= seconds(1)) 
        {
            ClockForScoreBoard.restart();
        }
    }

    void LoadTextureFromDiskOfScoreBoard ()
    {
        if (!HasScoreBoardTextureLoaded) 
        {
            if (!ScoreBoardTexture.loadFromFile("./Assets/UI/ScoreBoard.png")) 
            {
                cout << "Texture from ./Assets/UI/ScoreBoard.png could not be loaded properly\n";
                
            }
            else 
            {
                HasScoreBoardTextureLoaded = true;
                cout << "Texture from ./Assets/UI/ScoreBoard.png is loaded properly\n";
                ScoreBoard.setTexture(&ScoreBoardTexture);
            }
        }
        return; 
    }

    void LoadScoreFontAndSetIt ()
    {
        if (!HasScoreFontLoded)
        {
            if (!ScoreFont.loadFromFile("./Assets/UI/HomeVideo.ttf"))
            {
                cout << "Score Font Could Not Load Properly\n";
            }
            else 
            {
                cout << "Score Font Was Loaded Properly\n";
                HasScoreFontLoded = true;
                Score.setFont(ScoreFont);
            }
        }
    }

    void MoveScoreBoardInTheScreenAndDrawThem (RenderWindow& window, Snake& snake)
    {
        if 
        (
            snake.SnakeHead.getPosition() != Vector2f(16, 16) && snake.SnakeHead.getPosition() != Vector2f(32, 16) && snake.SnakeHead.getPosition() != Vector2f(48, 16) && 
            snake.SnakeFood.getPosition() != Vector2f(16, 16) && snake.SnakeFood.getPosition() != Vector2f(32, 16) && snake.SnakeFood.getPosition() != Vector2f(48, 16)    
        ) 
        {
            window.draw(ScoreBoard);
            window.draw(Score);
        }
    }

    void LoadAllTextures ()
    {
        LoadTextureFromDiskOfScoreBoard();
        LoadScoreFontAndSetIt();
    }
};

struct UI 
{
    UIWhilePlaying UiWhilePlaying;
    UIWhileInHomeScreen UiWhileInHomeScreen;

    void LoadAllTexturesOfGame ()
    {
        UiWhileInHomeScreen.LoadAllTextures();
        UiWhilePlaying.LoadAllTextures();
    }
};