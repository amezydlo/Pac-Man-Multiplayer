#include "Game.h"

Game::Game() : running(true), window(sf::VideoMode({ 1600, 900 }), "PacMan")
{
	window.setActive(false);
}

void Game::start() {
	gameThread = std::thread(&Game::gameLoop, this);

	eventLoop();

	if (gameThread.joinable()) {
		gameThread.join();
	}

}


void Game::eventLoop() {
	while (running && window.isOpen()) {
		while (const std::optional event = window.pollEvent())
		{
			if (event->is<sf::Event::Closed>()) {
				running = false;
			}
		}
	}
}

void Game::gameLoop() {
	window.setActive(true);
	sf::Clock clock;
	sf::Time deltaFrameTime = sf::Time::Zero;
	sf::Time deltaCounterTime = sf::Time::Zero;

	sf::Time lastTime = clock.getElapsedTime();

	// counters
	int updateCounter = 0;
	int renderCounter = 0;

	while (running) {
		// time measuring happens here
		auto currentTime = clock.getElapsedTime();
		auto elapsedTime = currentTime - lastTime;
		lastTime = currentTime;

		// udpate timers
		deltaFrameTime += elapsedTime;
		deltaCounterTime += elapsedTime;

		// dealing with updates
		while (deltaFrameTime >= US_PER_SECOND) {
			update();
			updateCounter++;

			deltaFrameTime -= US_PER_SECOND;
		}

		// rendering !
		render();
		renderCounter++;


		// displaying counters
		if (deltaCounterTime >= sf::seconds(1)) {
			std::cout << "UPS: " << updateCounter << std::endl;
			std::cout << "FPS: " << renderCounter << std::endl;

			deltaCounterTime = sf::Time::Zero;
			updateCounter = 0;
			renderCounter = 0;
		}
	}
	window.close();
}

void Game::update() {

}

void Game::render() {

}