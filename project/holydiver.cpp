#include "GameManager.hpp"

int main (void)
{
    srand(static_cast<unsigned int>(time(nullptr))); // for random move generate seed value; 

	ControlManager controller; 
	controller.run();

	return 0; 

}