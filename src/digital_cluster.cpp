#include "application.h"
#include <unistd.h>
#include <thread>	
#include <mutex>

#define WINDOW_WIDTH 1920.0
#define WINDOW_HEIGTH 1080.0

int main(int argc, char const *argv[])
{
	Application app = Application(WINDOW_WIDTH, WINDOW_HEIGTH);
    app.run();

	return 0;
}
