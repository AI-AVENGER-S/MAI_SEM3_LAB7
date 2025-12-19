#include "dungeon.hpp"
#include "npc_factory.hpp"
#include "observer_console.hpp"
#include "observer_file.hpp"
#include <vector>
#include <string>
#include <ctime>

int main() {
    std::srand(std::time(nullptr));

    Dungeon dungeon;
    
    ConsoleLogger consoleLogger;
    FileLogger fileLogger;
    dungeon.addObserver(&consoleLogger);
    dungeon.addObserver(&fileLogger);

    std::cout << "Generating 50 random NPCs..." << std::endl;
    
    std::vector<std::string> types = {"Rogue", "Knight", "Elf"};
    for (int i = 0; i < 50; ++i) {
        std::string type = types[std::rand() % 3];
        std::string name = type + "_" + std::to_string(i);
        int x = std::rand() % 100;
        int y = std::rand() % 100;
        
        dungeon.addNPC(NPCFactory::create(type, name, x, y));
    }

    std::cout << "Starting simulation for 30 seconds..." << std::endl;
    
    dungeon.run(30);

    return 0;
}