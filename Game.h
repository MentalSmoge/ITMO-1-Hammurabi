#pragma once
#include "CityStats.h"

class Game {
public:
    void run();
private:
    struct inputChanges;
    CityStats city;
    bool is_running = true;
    bool failed = false;
    void update(Game::inputChanges newChanges);
    void render();
    void saveAndExitInput();
    inputChanges input();
    void save(CityStats city);
    bool load(CityStats& city);
    bool loadIfExists();
};
