#include "World.hpp"
#include <fstream>
#include <algorithm>
#include <limits>
#include <queue>
#include <utility>

		void World::checkInitialPosition(char character, int x, int y) // check player, enemies, items initial position in map
		{
			if(character == 'p') 
			{
					player_data.setPositionX(x); // 0부터 시작함으로
					player_data.setPositionY(y);
			}

			// enemies 
			if(character == 'M') // movable
			{
					enemyContainer.push_back(make_unique<MoveableEnemy>(DEFAULTDAMAGE, x, y));
			}

			if(character == 'm') // fixed
			{
					enemyContainer.push_back(make_unique<FixedEnemy>(DEFAULTDAMAGE, x, y));
			}

		}

		bool World::checkPosition(int next_x, int next_y)
		{
			if(map == nullptr) // check map
			{
				std::cout <<  "Current map is not loaded ... " << endl; 
				return false;  
			}
			
			if(next_x < 0 || next_x >= mapSize // check position bound 
				|| next_y < 0 || next_y >= mapSize)
				{
					std::cout << "Position is Out of Bound ... " << endl;
					return false; 
				} 
  			
			bool canMove = false; 

				if(map[next_y][next_x] == 'o' || map[next_y][next_x] == 'O') canMove = true; 
				if(map[next_y][next_x] == 'm' || map[next_y][next_x] == 'M') canMove = true; 				
				if(map[next_y][next_x] == 'l' || map[next_y][next_x] == 'L') canMove = true; // [item] light 			
				if(map[next_y][next_x] == 'a' || map[next_y][next_x] == 'A') canMove = true; // [item] air (=oxygen) 				
				if(map[next_y][next_x] == 'F') canMove = true; 
				if(map[next_y][next_x] == 'x' || map[next_y][next_x] == 'X') canMove = false; 

			return canMove; 
		}


void World::calculationLightRange(int x, int y)
{
    if (!map || !lightmap) return;
    for (int dy=-1; dy<=1; ++dy) for (int dx=-1; dx<=1; ++dx)
        if (inBounds(x+dx,y+dy)) lightmap[y+dy][x+dx] = map[y+dy][x+dx];
}


		void World::checkEnemystate()
		{
			for(int i = 0 ; i < mapSize; i++)
			{
				for(int j =0; j < mapSize; j++)
				{
					if(lightmap[i][j] == 'M') 
					{
						auto* movingEnemy = dynamic_cast<MoveableEnemy*>(findEnemy(j, i));
						if(movingEnemy) movingEnemy->setMoveActive(true);
					}
				}
			}
		}

		void World::initialLightMap()
		{
			if(map == nullptr) return; 
			if(mapSize <= 0 ) return; 
			
			int initialX = player_data.getPositionX();
			int initialY = player_data.getPositionY();
			if(initialX < 0 || initialY < 0) return; 

			for(int i = 0; i < mapSize; i++)
			{
				if(i == 0){lightmap = new char*[mapSize];}
				lightmap[i] = new char[mapSize]; 
				for(int j = 0; j < mapSize; j++)
				{
					lightmap[i][j] = ' '; 
				}
			}

			lightmap[initialY][initialX] = 'p'; 
			player_data.setLightPositionX(initialX); 
			player_data.setLightPositionY(initialY); 
			calculationLightRange(initialX, initialY); 
			checkEnemystate();

		}

		bool World::inBounds(int x, int y)
		{
			return x >= 0 && x < mapSize &&
				y >= 0 && y < mapSize;
		}


		Enemy* World::findEnemy(int x, int y)
		{
			for(const auto& enemy : enemyContainer)
			{
				if(enemy->getPositionX() == x && enemy->getPositionY() == y)
				{
					return enemy.get(); 
				}
			}
			return nullptr; 
		}

		Item* World::findItem(int x, int y)
		{
			for(const auto& item : itemContainer)
			{
				if(item->getPositionX() == x && item->getPositionY() == y)
				{
					return item.get(); 
				}
			}
			return nullptr; 
		}

World::World(string file) : player_data(MAX_HEALTH, MAX_OXYGEN, INIT_LIVES, DEFAULTLIGHTCOUNT), filepath(file) {}
World::~World() { mapDelete(); }

		
		void World::start_splash_screen(void) 
		{
			cout <<endl<< "WELCOME to epic Holy Diver v0.01"<<endl;
			cout << "Enter commands and enjoy! (press q to quit at all times)"<<endl<<endl;
 		}

bool World::load_level()
{
    // Validate the entire file before replacing the current level.
    ifstream input(filepath);
    vector<string> rows;
    string row;
    while (getline(input, row)) {
        if (!row.empty() && row.back() == '\r') row.pop_back();
        rows.push_back(row);
    }
    if (!input.eof() || rows.empty() || rows.size() > 1000) {
        cout << "Cannot read map (maximum size: 1000).\n"; return false;
    }
    int players = 0, flags = 0, spawnX = 0, spawnY = 0;
    const int size = static_cast<int>(rows.size());
    for (int y = 0; y < size; ++y) {
        if (rows[y].size() != rows.size()) {
            cout << "Map must be square.\n"; return false;
        }
        for (int x = 0; x < size; ++x) {
            char& c = rows[y][x];
            if (string("pPoOxXmMlLaAF").find(c) == string::npos) {
                cout << "Unknown map tile.\n"; return false;
            }
            if (c == 'P' || c == 'p') { ++players; spawnX = x; spawnY = y; c = 'p'; }
            if (c == 'F') ++flags;
        }
    }
    if (players != 1 || flags > 1) {
        cout << "Map needs exactly one player and at most one flag.\n"; return false;
    }
    // Reject unreachable objectives; random objectives use this same reachable area.
    vector<vector<bool>> visited(size, vector<bool>(size, false));
    queue<pair<int,int>> pending;
    pending.push({spawnX, spawnY}); visited[spawnY][spawnX] = true;
    int reachableEmpty = 0; bool reachableFlag = false;
    const int dx[] = {1,-1,0,0}, dy[] = {0,0,1,-1};
    while (!pending.empty()) {
        const auto [x,y] = pending.front(); pending.pop();
        if (rows[y][x] == 'o' || rows[y][x] == 'O') ++reachableEmpty;
        if (rows[y][x] == 'F') reachableFlag = true;
        for (int d=0; d<4; ++d) {
            int nx=x+dx[d], ny=y+dy[d];
            if (nx<0 || ny<0 || nx>=size || ny>=size || visited[ny][nx] || rows[ny][nx]=='x' || rows[ny][nx]=='X') continue;
            visited[ny][nx]=true; pending.push({nx,ny});
        }
    }
    if ((flags == 1 && !reachableFlag) || (flags == 0 && reachableEmpty == 0)) {
        cout << "Map has no reachable objective.\n"; return false;
    }
    mapDelete(); enemyDelete(); player_data.playerReset(); isClearStage = false;
    mapSize = size;
    map = new char*[size]{};
    lightmap = new char*[size]{};
    for (int y=0; y<size; ++y) {
        map[y] = new char[size];
        copy(rows[y].begin(), rows[y].end(), map[y]);
        for (int x=0; x<size; ++x) checkInitialPosition(map[y][x],x,y);
    }
    // initialLightMap owns allocation of the visibility rows.
    delete[] lightmap; lightmap = nullptr;
    initialLightMap();
    if (flags == 0) {
        vector<pair<int,int>> candidates;
        for (int y=0; y<size; ++y) for (int x=0; x<size; ++x)
            if (visited[y][x] && (map[y][x]=='o' || map[y][x]=='O')) candidates.push_back({x,y});
        const auto [x,y] = candidates[static_cast<size_t>(rand()) % candidates.size()];
        map[y][x]='F';
    }
    itemRandomPlace(3); updateCurrentState();
    cout << "Map Load Complete\n";
    return true;
}


void World::itemRandomPlace(int num)
{
    vector<pair<int,int>> cells;
    for(int y=0;y<mapSize;++y) for(int x=0;x<mapSize;++x)
        if(map[y][x]=='o' || map[y][x]=='O') cells.push_back({x,y});
    while(num-- > 0 && !cells.empty()) {
        size_t index=static_cast<size_t>(rand()) % cells.size();
        const auto [x,y]=cells[index];
        map[y][x]=itemType[rand()%2];
        cells.erase(cells.begin()+static_cast<ptrdiff_t>(index));
    }
    updateCurrentState();
}


void World::flagRandomPlace()
{
    // Objectives are placed once by load_level(), after reachability validation.
}


		void World::storeItem(char item, int posX, int posY)
		{
				// step1. collectible item ; itemContainer 삽입 
				if(item == 'l' || item == 'L')
				{
					itemContainer.push_back(make_unique<Battery>(posX,posY));
					lightitem++; 
				}

				if(item == 'a' || item == 'A')
				{
					itemContainer.push_back(make_unique<Oxygen>(posX, posY));
					oxygenitem++; 
				}

				map[posY][posX] = lightmap[posY][posX] = 'o'; 
		}


void World::mapDelete()
{
    for(int i=0;i<mapSize;++i) {
        if(map) delete[] map[i];
        if(lightmap) delete[] lightmap[i];
    }
    delete[] map; delete[] lightmap;
    map=nullptr; lightmap=nullptr; mapSize=0;
}


		void World::itemDelete(){itemContainer.clear(); lightitem=0; oxygenitem=0;}
		void World::enemyDelete(){ enemyContainer.clear();}

void World::gameReset()
{
    cout << "Restart current level? [y/n]: ";
    string answer;
    if (getline(cin,answer) && (answer=="y" || answer=="Y")) restoreLevel();
}
void World::restoreLevel()
{
    if(load_level()) itemDelete();
}


bool World::filePathChange(string newFile)
{
    string previous=filepath; filepath=newFile;
    if(load_level()) {
        const size_t slash=newFile.find_last_of("/\\");
        const string name=newFile.substr(slash==string::npos ? 0 : slash+1);
        if(name.size()==8 && name.substr(0,3)=="Map" && name.substr(4)==".txt" && name[3]>='0' && name[3]<='2') stagelevel=name[3]-'0';
        return true;
    }
    filepath=previous; return false;
}


		void World::render_screen(void)
		{
			if(!player_data.getIsAlive()) 
			{
				cout << endl; 
				cout << "*******  GAME OVER *******" << endl;
				cout << "Restart : r" << endl;
				cout << "Quit : q" << endl; 
				cout << endl; 
				return; 
			}

			// 맵 그리기 (다른 맵으로 교체해야 함)
			for(int y=0; y < mapSize; y++)
			{
				for(int x =0; x < mapSize; x++)
				{
					// cout << map[y][x] << " " ;  
					cout << lightmap[y][x] << " "; 
				}
				cout << endl; 
			}
			cout << endl; 
			cout << "*******  PLAYER STATUS *******" << endl;
			cout << "Health : " << player_data.getHealth() << ", " << "Oxygen : " << player_data.getOxygen() <<  ", " << "Light Count : " << player_data.getLightCount() << endl; 
			// player lives 는 나중에 추가 (아마 game over 횟수에 들어가겠지)

		}

		void World::playerMove(int input_x, int input_y)
		{
			int curr_x = player_data.getPositionX(); 
			int curr_y = player_data.getPositionY(); 
			int next_x = curr_x + input_x; 
			int next_y = curr_y + input_y; 

			bool checkPlayerMove = checkPosition(next_x, next_y); 
			bool checkPlayerState = getPlayerCurrentState(); 


			if(map == nullptr || lightmap == nullptr || !checkPlayerState) return;

			player_data.oxyzenCalculator(); // 이동 가능 여부 상관없이 이동 시도 많으로 산소 소비 발생해야 함.
			checkPlayerState = player_data.getIsAlive();
			if(!checkPlayerState) return;

			if(!inBounds(next_x, next_y) || !inBounds(curr_x, curr_y)) return;
			if(!checkPosition(next_x, next_y)) return;
			char target = map[next_y][next_x];

			if (target == 'x' || target == 'X') return;
			// if enemy 충돌 -> damage 연산 호출 (player가 이동한 경우)
            if(target == 'm' || target == 'M') {
                player_data.takeDamage(findDamage(next_x,next_y));
                enemyContainer.erase(remove_if(enemyContainer.begin(),enemyContainer.end(),
                    [=](const auto& enemy){return enemy->getPositionX()==next_x && enemy->getPositionY()==next_y;}),enemyContainer.end());
                map[next_y][next_x]='o';
                if(!getPlayerCurrentState()) return;
            }

			if(target == 'l' || target == 'L' || target == 'a' || target == 'A')
			{
				// step1. collectible item ; itemContainer 삽입 
				storeItem(target, next_x, next_y); 

				// step2. item 사용여부 물어보기 
				cout << "Your Item is stored! " << endl; 
				// step3. item 사용 
				chooseItem(); 

 			}

			if(target == 'F')
			{
				isClearStage = true;
                map[next_y][next_x] = 'o'; 
			}

			if(checkPlayerMove && getPlayerCurrentState()) 
			{
				swap(map[curr_y][curr_x], map[next_y][next_x]); 
				swap(lightmap[curr_y][curr_x], lightmap[next_y][next_x]); 
				
				player_data.setPositionX(next_x); 
				player_data.setPositionY(next_y);

				// if player move vision position also automatically cange 
				player_data.setLightPositionX(next_x); 
				player_data.setLightPositionY(next_y); 
				calculationLightRange(next_x, next_y); 
				checkEnemystate();
	  
			}

			return; 
		}

		void World::LightMove(int input_x, int input_y)
		{
			if (!map || !player_data.getIsAlive()) return;
            int curr_count = player_data.getLightCount(); 
			if(curr_count <= 0) return; 
			curr_count-= 1; 
			player_data.setLightCount(curr_count);

			// step 1. 현재 light 좌표 가지고 와야함 (player)
			int next_lightX = player_data.getPositionX() + input_x; 
			int next_lightY = player_data.getPositionY() + input_y; 
			if(next_lightX < 0 || next_lightX >= mapSize) return; 
			if(next_lightY < 0 || next_lightY >= mapSize) return; 

			player_data.setLightPositionX(next_lightX); 
			player_data.setLightPositionY(next_lightY);  
			
			// step 2. 입력만큼 이동 
			calculationLightRange(next_lightX, next_lightY);
            checkEnemystate(); 
			return; 
		}


void World::enemyMove()
{
    if(!map || !player_data.getIsAlive()) return;
    checkEnemystate();
    for(auto it=enemyContainer.begin(); it!=enemyContainer.end();) {
        Enemy& enemy=**it;
        const int oldX=enemy.getPositionX(), oldY=enemy.getPositionY();
        int nextX=oldX, nextY=oldY;
        if(!enemy.proposeMove(nextX,nextY) || !inBounds(nextX,nextY)) {++it; continue;}
        // Check the player before terrain: their tile is 'p', not open water.
        if(checkCollideEnemy(player_data.getPositionX(),player_data.getPositionY(),nextX,nextY)) {
            player_data.takeDamage(enemy.givedamage());
            map[oldY][oldX]='o'; it=enemyContainer.erase(it);
            if(!player_data.getIsAlive()) break;
            continue;
        }
        // Enemies cannot displace objectives, items, or other enemies.
        if(map[nextY][nextX]!='o' && map[nextY][nextX]!='O') {++it; continue;}
        map[oldY][oldX]='o'; map[nextY][nextX]='M';
        enemy.setPositionX(nextX); enemy.setPositionY(nextY); ++it;
    }
}


		int World::findDamage(int x, int y)
		{
			int damage = 0;
			for(const auto& enemy : enemyContainer)
			{
				int enemyPosX = enemy->getPositionX();
				int enemyPosY = enemy->getPositionY();

				if(x == enemyPosX && y == enemyPosY) 
				{
					damage = enemy->givedamage();
					break; 
				}
			}
			return damage;  
		}

void World::chooseItem()
{
    cout << "Battery: " << lightitem << ", Oxygen: " << oxygenitem
         << "\nUse item [0: back, 1: battery, 2: oxygen]: ";
    string choice; if(!getline(cin,choice)) return;
    if(choice=="1") useItem('l');
    else if(choice=="2") useItem('a');
    else if(choice!="0") cout << "Invalid selection.\n";
}


void World::useItem(char type)
{
    for(auto it=itemContainer.begin();it!=itemContainer.end();++it) {
        if((*it)->getType()!=type) continue;
        player_data.useItem((*it)->getPoint(),type);
        itemContainer.erase(it);
        if(type=='l') --lightitem; else if(type=='a') --oxygenitem;
        return;
    }
    cout << "No item of that type.\n";
}


		bool World::checkCollideEnemy(int playerX, int playerY, int enemyX, int enemyY)
		{
			bool collide = false; 

			if(playerX == enemyX && playerY == enemyY) collide = true; 

			return collide; 
		}

void World::checkstageClear() {}


bool World::stageUpgrade()
{
    if(!isClearStage) return false;
    // Resolve subsequent maps beside the chosen starting map.
    const size_t slash=filepath.find_last_of("/\\");
    const string directory=slash==string::npos ? "" : filepath.substr(0,slash+1);
    const int nextStage=stagelevel+1;
    if(!filePathChange(directory+"Map"+to_string(nextStage)+".txt")) return false;
    stagelevel=nextStage; return true;
}


		bool World::getStageClear(){return isClearStage;}
		int  World::getCurrStagelevel(){return stagelevel;} 

		void World::updateCurrentState()
		{
		   for(int i = 0;  i < mapSize; i++)
		   {
				for(int j =0; j < mapSize; j++)
				{
					if(lightmap[i][j] != ' '){lightmap[i][j] = map[i][j];}
				}
		   }
		}

		int World::getMapSize() { return mapSize; }
		bool World::getPlayerCurrentState() {return player_data.getIsAlive();}
		
		void World::generatoRandPos(int& posX, int& posY)
		{
			if(mapSize<=0) {posX=posY=-1; return;}
            posX = rand() % mapSize;
			posY = rand() % mapSize; 
		}

