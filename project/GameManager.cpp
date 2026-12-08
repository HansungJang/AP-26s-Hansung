#include "GameManager.hpp"
#include <cctype>

ControlManager::ControlManager(string filename) : game(filename), file(filename), playingState(true)
{
    game.start_splash_screen();
    setFilePath();
    if(playingState) game.render_screen();
}
void ControlManager::setFilePath()
{
    string path;
    while(true) {
        cout << "Map path (Enter: " << file << ", q: quit): ";
        if(!getline(cin,path) || path=="q" || path=="Q") {end(); return;}
        if(path.empty()) path=file;
        if(game.filePathChange(path)) {file=path; return;}
        cout << "Please choose a valid map.\n";
    }
}
void ControlManager::read_input()
{
    surfaceRequested=false;
    string line;
    cout << "Command [WASD move, IJKL light, U item, R restart, E surface, Q quit]: ";
    if(!getline(cin,line)) {end(); return;}
    if(line.size()!=1) return;
    const char input=static_cast<char>(tolower(static_cast<unsigned char>(line[0])));
    if(input=='q') {end(); return;}
    if(input=='r') {restart(); return;}
    if(!game.getPlayerCurrentState()) return;
    switch(input) {
        case 'w': playerMove(0,-1); break;
        case 'a': playerMove(-1,0); break;
        case 's': playerMove(0,1); break;
        case 'd': playerMove(1,0); break;
        case 'i': LightMove(0,-1); break;
        case 'j': LightMove(-1,0); break;
        case 'k': LightMove(0,1); break;
        case 'l': LightMove(1,0); break;
        case 'u': game.chooseItem(); break;
        case 'e':
            // Surface after collecting F to advance; otherwise restore this level.
            surfaceRequested=true;
            if(!game.getStageClear()) {game.restoreLevel(); cout << "Surfaced; current level restored.\n";}
            break;
        default: cout << "Unknown command.\n"; break;
    }
}
void ControlManager::playerMove(int x,int y) {game.playerMove(x,y);}
void ControlManager::LightMove(int x,int y) {game.LightMove(x,y);}
void ControlManager::stateUpdate()
{
    if(!surfaceRequested) game.enemyMove();
    game.updateCurrentState(); game.render_screen(); checkStageClear();
}
void ControlManager::run()
{
    while(playingState) {read_input(); if(playingState) stateUpdate();}
}
void ControlManager::restart() {game.gameReset(); surfaceRequested=true;}
void ControlManager::checkStageClear()
{
    if(!game.getPlayerCurrentState() || !game.getStageClear()) return;
    if(!surfaceRequested) {cout << "Flag collected! Press E to surface and finish this level.\n"; return;}
    if(game.getCurrStagelevel()+1>=MaxstageLevel) {
        cout << "You completed all stages!\n"; end(); return;
    }
    cout << "Level complete. Next stage? [0: yes, 1: quit]: ";
    string choice;
    while(getline(cin,choice)) {
        if(choice=="1") {end(); return;}
        if(choice=="0") {
            if(!game.stageUpgrade()) {cout << "Next map unavailable; collected flag retained.\n"; return;}
            game.render_screen(); return;
        }
        cout << "Enter 0 or 1: ";
    }
    end();
}
void ControlManager::end() {playingState=false; cout << "BYE!\n";}
bool ControlManager::getPlayingState() {return playingState;}
