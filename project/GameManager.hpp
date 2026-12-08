#pragma once

#include "World.hpp"

class ControlManager
{
	private : 
		World game; 
		string file;
		bool playingState; 
		int MaxstageLevel = 3; 
		 
		bool surfaceRequested = false;
        



	public : 
		ControlManager(string filename = "Map/Map0.txt"); 

		void read_input();
 		
		void playerMove(int x, int y); 
		void LightMove(int x, int y);
		void setFilePath();
		void stateUpdate();
		void run();

		void checkStageClear();  
		                                 		 
		void restart();
		void end(); 
		bool getPlayingState();

}; 

