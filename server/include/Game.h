#include <chrono>
#include <iostream>

class Game {
public:
	void start();

private:
	void gameLoop();
	void update();

	bool running = false;

	static constexpr int MICRO_SECONDS_IN_SECOND = 1000000;
	static constexpr int UPS = 60;
	static constexpr int US_PER_SECOND = MICRO_SECONDS_IN_SECOND / UPS;
};