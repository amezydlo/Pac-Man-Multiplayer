#include "Game.h"
#include <thread>

void Game::start() {
	running = true;
    gameLoop();
}

void Game::gameLoop() {
	using clock = std::chrono::high_resolution_clock;

	auto lastTime = clock::now();
    auto deltaTime = std::chrono::microseconds(0);
    auto deltaCounter = std::chrono::microseconds(0);

	int updateCounter = 0;

	while (running) {
        auto currentTime = clock::now();
        auto elapsedTime = std::chrono::duration_cast<std::chrono::microseconds>(currentTime - lastTime);
        lastTime = currentTime;

        //std::cout << elapsedTime << std::endl;

        deltaTime += elapsedTime;
        deltaCounter += elapsedTime;

        while (deltaTime >= std::chrono::microseconds(US_PER_SECOND)) {
            update();
            updateCounter++;
            deltaTime -= std::chrono::microseconds(US_PER_SECOND);
        }

        if (deltaCounter >= std::chrono::seconds(1)) {
            std::cout << "UPS: " << updateCounter << std::endl;

            deltaCounter = std::chrono::microseconds(0);
            updateCounter = 0;
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }
}

void Game::update() {
}