#include <iostream>
#include <vector>
#include <memory>
#include <string>
#include <fstream>
#include <sstream>
#include <cassert>
#define private public
#include "../World.hpp"
#undef private
void writeMap(const std::string& text) {std::ofstream("testmap.txt")<<text;}
int main() {
 World w("testmap.txt");
 for(const auto& bad : {"", "po\noo\noo\n", "poo\nooo\n", "pp\noo", "pz\noo", "px\nxx"}) {
  writeMap(bad); assert(!w.load_level()); assert(w.map==nullptr);
 }
 writeMap("poo\nooo\nooo"); assert(w.load_level());
 assert(w.lightmap[1][1]!=' '); assert(w.mapSize==3);
 auto old=w.map; assert(!w.filePathChange("missing.txt")); assert(w.map==old);
 w.itemRandomPlace(10000); // Must finish even when the map has no free cells.
 w.player_data.oxyzenCalculator(-10);
 w.itemContainer.push_back(std::make_unique<Battery>(0,0)); w.lightitem=1;
 w.useItem('a'); assert(w.oxygenitem==0 && w.lightitem==1);
 w.useItem('l'); assert(w.lightitem==0 && w.itemContainer.empty());
 w.isClearStage=true; w.restoreLevel(); assert(!w.isClearStage); assert(w.player_data.getOxygen()==100);
 int flags=0; for(int y=0;y<3;++y) for(int x=0;x<3;++x) flags+=w.map[y][x]=='F'; assert(flags==1);
 writeMap("pxo\nooo\nooo"); assert(w.load_level()); w.playerMove(1,0);
 assert(w.player_data.getPositionX()==0 && w.player_data.getOxygen()==99);
 writeMap("pmo\nooo\nooo"); assert(w.load_level()); w.playerMove(1,0);
 assert(w.player_data.getHealth()==90 && w.enemyContainer.empty());
 writeMap("poooo\nooooo\nooMoo\nooooo\nooooo"); assert(w.load_level());
 auto* moving=dynamic_cast<MoveableEnemy*>(w.enemyContainer.front().get()); assert(!moving->getMoveActive());
 w.player_data.setPositionX(1); w.player_data.setPositionY(0); w.LightMove(0,1); assert(moving->getMoveActive());
 writeMap("pMoo\noooo\noooo\noooo"); assert(w.load_level());
 for(int i=0;i<1000 && !w.enemyContainer.empty();++i) w.enemyMove();
 assert(w.enemyContainer.empty() && w.player_data.getHealth()==90);
 w.player_data.oxyzenCalculator(-100); assert(!w.getPlayerCurrentState());
 w.restoreLevel(); assert(w.getPlayerCurrentState());
 std::cout<<"ALL REGRESSION CHECKS PASSED\n";
}
