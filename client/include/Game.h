#include <SFML/Window.hpp>
#include <SFML/System.hpp>
#include <thread>
#include <atomic>

// for debugging
#include <iostream>

class Game {
public:
	Game();
	void start();

private:
	void eventLoop();
	void gameLoop();
	void update();
	void render();

	static constexpr int MICRO_SECONDS_IN_SECOND = 1000000;
	static constexpr float UPS = 60.0;
	inline static const sf::Time US_PER_SECOND = sf::microseconds(MICRO_SECONDS_IN_SECOND / UPS);

	std::atomic<bool> running;
	std::thread gameThread;
	sf::Window window;

};