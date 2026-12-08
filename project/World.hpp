#pragma once

#include "Player.hpp"
#include "Enemy.hpp"
#include "Item.hpp"
#include <iostream>
#include<vector>
#include <stdio.h>
#include <stdlib.h>
#include <string>

using namespace std; 

class World
{
	private:
		char** map = nullptr;
		char** lightmap = nullptr; 
		int mapSize = 0;
		int DEFAULTDAMAGE = 10; 
		int DEFAULTLIGHTCOUNT = 5; // level에 따라 바뀌어야함. 
		Player player_data;
		vector<unique_ptr<Enemy>> enemyContainer; 
		// Item container 보관할 수 있어야함 
		vector<unique_ptr<Item>> itemContainer; 
		vector<char> itemType = {'l', 'a'}; 
		int lightitem = 0; 
		int oxygenitem = 0; 
		 
		bool isClearStage = false; 
		string filepath; 
		int stagelevel = 0; 

		void checkInitialPosition(char character, int x, int y); 
		bool checkPosition(int next_x, int next_y);
		void calculationLightRange(int x, int y);
		void checkEnemystate();
		void initialLightMap();
		bool inBounds(int x, int y);
		Enemy* findEnemy(int x, int y);
		Item* findItem(int x, int y); 

	public:
		World(string file);
        ~World();
        World(const World&) = delete;
        World& operator=(const World&) = delete; 
		void start_splash_screen(void) ;
		bool load_level();
 		void mapDelete(); 
		void itemDelete(); 
		void enemyDelete(); 
		void gameReset();
		bool filePathChange(string newFile);
		void render_screen(void);
		void playerMove(int input_x, int input_y);
		void LightMove(int input_x, int input_y);
 		void enemyMove(); 
		int findDamage(int x, int y);
	 
		bool checkCollideEnemy(int playerX, int playerY, int enemyX, int enemyY);
		void updateCurrentState(); 
		int getMapSize(); 
		bool getPlayerCurrentState();  

		// Item 호출 l: light, a : air(=oxygen)
		void itemRandomPlace(int num); // number of item; item placed random position on the map  
		void storeItem(char item, int posX, int posY); // store player collectible item
		void chooseItem(); 
		void useItem(char type); 

		void flagRandomPlace();  // 종료조건 배치 ; F : find flag complete stage
		void checkstageClear();  // 스테이지 종료 확인 
		bool stageUpgrade(); 
		bool getStageClear(); 
		int  getCurrStagelevel(); 

		// 새로 추가되어야 하는 기능		
		// 1. 맵의 진행률 (다음 레벨 해금 조건) :  (= 아이템 수집률, 맵의 탐색 비율 (전체맴의 크기 대비 얼마만큼 찾아졌는지)) 
		// 2. Hall Of Fame 파일 : 모든 맵 달성 [순번 : 이름 : 날짜] list 문셔 기록 
		// 3. 긴급구조 : 버튼 횟수 제한, 즉시 표면 산소, 배터리 기본 초기화/ 아이템 모두 잃음)
	
		// 4. 맵 선택(게임 플레이 일시중지) : 전 레벨 이동, 현재레벨 다시 시작

		//난이도 높은 : [1, 4]
		//난이도 중하 2 >> 현재 출력 및 종료 조건에 추가 (종료 조건 대신 맴선택 기능 이어지게 )수정
		//난이도 하 3 >> 표면 긴급구조 (map 새로 시작할떼마다 1회 제공, 단 사용시 아이템 박스 clear)

		// 우선순위 : 현재 맵 level 알고 있어여함, 맵 선택 기능 

		// helper function 
		void generatoRandPos(int& posX, int& posY);
        void restoreLevel(); 
 
};