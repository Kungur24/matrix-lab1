#include "AppManager.h"
#include "ConsoleHelper.h"
#include "Figure.h"
#include "Line.h"
#include "Explosion.h"
#include "LinkedList.h"
#include "ArrayList.h"

#include <iostream>
#include <string>
#include <sstream>
#include <cstdlib>
#include <ctime>
#include <memory>
#include <chrono>

namespace
{
    bool parseInteger(const char* text, int& value)
    {
        std::stringstream stream(text);
        stream >> value;
        return stream && stream.eof();
    }

    bool validYesNo(const std::string& value)
    {
        return value == "Y" || value == "y" ||
            value == "N" || value == "n";
    }

    int readValidatedInt(const std::string& prompt, int minVal, int maxVal)
    {
        std::string input;
        int value = 0;

        while (true)
        {
            std::cout << prompt;
            std::getline(std::cin, input);

            std::stringstream stream(input);
            char extra;

            if ((stream >> value) &&
                !(stream >> extra) &&
                value >= minVal && value <= maxVal)
            {
                return value;
            }

            std::cout << "Enter an integer from " << minVal << " to " << maxVal << ".\n";
        }
    }
}

void AppManager::showHelp() const
{
    std::cout
        << "Matrix - Laboratory work 4, variant 13\n\n"
        << "Usage:\n"
        << "  matrix.exe\n"
        << "  matrix.exe FREQUENCY SPEED LENGTH Y|N PROBABILITY MIN_RADIUS MAX_RADIUS\n"
        << "  matrix.exe --help\n"
        << "  matrix.exe /?\n\n"
        << "FREQUENCY: 1..30 lines per second\n"
        << "SPEED: 1..30 characters per second\n"
        << "LENGTH: 1..30 characters\n"
        << "Y/N: epilepsy mode on/off\n"
        << "PROBABILITY: 1..1000 explosion probability per step\n"
        << "MIN_RADIUS: 1..10 minimum explosion radius\n"
        << "MAX_RADIUS: MIN_RADIUS..10 maximum explosion radius\n";
}

bool AppManager::parseArguments(
    int argc, char* argv[],
    int& frequency, int& speed, int& length, bool& epilepsy,
    int& explosionProb, int& minRadius, int& maxRadius)
{
    if (argc == 2 &&
        (std::string(argv[1]) == "--help" ||
            std::string(argv[1]) == "/?"))
    {
        showHelp();
        return false;
    }

    if (argc != 8)
    {
        std::cerr << "Expected 7 parameters: FREQUENCY SPEED LENGTH Y/N PROBABILITY MIN_RADIUS MAX_RADIUS.\n";
        showHelp();
        return false;
    }

    if (!parseInteger(argv[1], frequency) || frequency < 1 || frequency > 30)
    {
        std::cerr << "Frequency must be from 1 to 30.\n";
        return false;
    }

    if (!parseInteger(argv[2], speed) || speed < 1 || speed > 30)
    {
        std::cerr << "Speed must be from 1 to 30.\n";
        return false;
    }

    if (!parseInteger(argv[3], length) || length < 1 || length > 30)
    {
        std::cerr << "Length must be from 1 to 30.\n";
        return false;
    }

    std::string mode = argv[4];
    if (!validYesNo(mode))
    {
        std::cerr << "Epilepsy mode must be Y or N.\n";
        return false;
    }
    epilepsy = (mode == "Y" || mode == "y");

    if (!parseInteger(argv[5], explosionProb) || explosionProb < 1 || explosionProb > 1000)
    {
        std::cerr << "Explosion probability must be from 1 to 1000.\n";
        return false;
    }

    if (!parseInteger(argv[6], minRadius) || minRadius < 1 || minRadius > 10)
    {
        std::cerr << "Minimum radius must be from 1 to 10.\n";
        return false;
    }

    if (!parseInteger(argv[7], maxRadius) || maxRadius < minRadius || maxRadius > 10)
    {
        std::cerr << "Maximum radius must be from " << minRadius << " to 10.\n";
        return false;
    }

    return true;
}

bool AppManager::readInteractive(
    int& frequency, int& speed, int& length, bool& epilepsy,
    int& explosionProb, int& minRadius, int& maxRadius)
{
    frequency = readValidatedInt("Line frequency (1-30): ", 1, 30);
    speed = readValidatedInt("Line speed (1-30): ", 1, 30);
    length = readValidatedInt("Line length (1-30): ", 1, 30);

    std::string input;
    while (true)
    {
        std::cout << "Epilepsy mode (Y/N): ";
        std::getline(std::cin, input);

        if (validYesNo(input))
        {
            epilepsy = (input == "Y" || input == "y");
            break;
        }

        std::cout << "Enter Y or N.\n";
    }

    explosionProb = readValidatedInt("Explosion probability (1-1000): ", 1, 1000);
    minRadius = readValidatedInt("Minimum explosion radius (1-10): ", 1, 10);
    maxRadius = readValidatedInt(
        "Maximum explosion radius (" + std::to_string(minRadius) + "-10): ",
        minRadius, 10);

    return true;
}

ArrayList<int> AppManager::generateSpawnDelays(int frequency) const
{
    ArrayList<int> delays(frequency);

    for (int i = 0; i < frequency; ++i)
    {
        delays.pushBack(std::rand() % 1001);
    }

    delays.sort();
    return delays;
}

void AppManager::animate(
    int frequency, int speed, int length, bool epilepsy,
    int explosionProb, int minRadius, int maxRadius)
{
    std::srand(static_cast<unsigned int>(std::time(nullptr)));

    ConsoleHelper::clear();
    ConsoleHelper::hideCursor();

    using Clock = std::chrono::steady_clock;

    LinkedList<std::unique_ptr<Figure>> figures;
    auto secondStart = Clock::now();
    ArrayList<int> spawnDelays = generateSpawnDelays(frequency);
    std::size_t nextSpawnIndex = 0;

    while (true)
    {
        auto now = Clock::now();
        auto elapsedMs = std::chrono::duration_cast<std::chrono::milliseconds>(now - secondStart).count();

        if (elapsedMs >= 1000)
        {
            while (nextSpawnIndex < spawnDelays.size())
            {
                figures.pushBack(std::make_unique<Line>(length, speed, epilepsy, true));
                ++nextSpawnIndex;
            }

            secondStart = now;
            spawnDelays = generateSpawnDelays(frequency);
            nextSpawnIndex = 0;
            elapsedMs = 0;
        }

        while (nextSpawnIndex < spawnDelays.size() && elapsedMs >= spawnDelays[nextSpawnIndex])
        {
            figures.pushBack(std::make_unique<Line>(length, speed, epilepsy, true));
            ++nextSpawnIndex;
        }

        int screenW = ConsoleHelper::width();
        int screenH = ConsoleHelper::height();
        bool anyMoved = false;

        LinkedList<std::unique_ptr<Figure>> newExplosions;

        for (auto& fig : figures)
        {
            if (fig->update(now, screenW, screenH))
            {
                fig->erase();
                anyMoved = true;

                if (auto* line = dynamic_cast<Line*>(fig.get()))
                {
                    if (line->isHeadOnScreen() && (std::rand() % 1000 + 1) <= explosionProb)
                    {
                        int radius = minRadius + std::rand() % (maxRadius - minRadius + 1);
                        newExplosions.pushBack(
                            std::make_unique<Explosion>(line->headX(), line->headY(), radius));
                        line->shrinkByOne();
                    }
                }
            }
        }

        for (auto& exp : newExplosions)
        {
            figures.pushBack(std::move(exp));
            anyMoved = true;
        }

        if (anyMoved)
        {
            for (const auto& fig : figures)
            {
                fig->draw();
            }
        }

        for (std::size_t i = 0; i < figures.size(); )
        {
            if (figures[i]->finished())
            {
                figures.removeAt(i);
            }
            else
            {
                ++i;
            }
        }

        ConsoleHelper::sleepMilliseconds(5);
    }
}

int AppManager::run(int argc, char* argv[])
{
    int frequency = 5;
    int speed = 10;
    int length = 10;
    bool epilepsy = false;
    int explosionProb = 100;
    int minRadius = 1;
    int maxRadius = 4;

    if (argc == 1)
    {
        readInteractive(frequency, speed, length, epilepsy, explosionProb, minRadius, maxRadius);
    }
    else
    {
        if (!parseArguments(argc, argv, frequency, speed, length, epilepsy, explosionProb, minRadius, maxRadius))
            return 0;
    }

    animate(frequency, speed, length, epilepsy, explosionProb, minRadius, maxRadius);
    return 0;
}
