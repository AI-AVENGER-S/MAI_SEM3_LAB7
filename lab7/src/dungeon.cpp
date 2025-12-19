#include "dungeon.hpp"
#include <iostream>
#include <chrono>
#include <random>
#include <algorithm>
#include "rogue.hpp"
#include "knight.hpp"
#include "elf.hpp"

std::mutex printMutex;

Dungeon::Dungeon() {}

Dungeon::~Dungeon() {
    gameRunning = false;
    queueCv.notify_all();
    for (auto& t : threads) {
        if (t.joinable()) t.join();
    }
}

void Dungeon::addNPC(std::shared_ptr<NPC> npc) {
    npcs.push_back(npc);
}

void Dungeon::addObserver(IObserver* observer) {
    observers.push_back(observer);
}

int Dungeon::rollDice() {
    static thread_local std::mt19937 gen(std::random_device{}());
    std::uniform_int_distribution<> dis(1, 6);
    return dis(gen);
}


void Dungeon::movementLogic() {
    while (gameRunning) {
        {
            std::unique_lock<std::shared_mutex> lock(npcMutex);
            
            for (auto& npc : npcs) {
                if (!npc->isAlive()) continue;

                int moveDist = npc->getMoveDistance();
                
                int dx = (rand() % (moveDist * 2 + 1)) - moveDist;
                int dy = (rand() % (moveDist * 2 + 1)) - moveDist;
                
                npc->move(dx, dy, MAP_SIZE, MAP_SIZE);
            }

            for (auto& attacker : npcs) {
                if (!attacker->isAlive()) continue;
                
                for (auto& defender : npcs) {
                    if (attacker == defender) continue;
                    if (!defender->isAlive()) continue;

                    if (attacker->canKill(*defender)) {
                        double dist = attacker->getPosition().distanceTo(defender->getPosition());
                        if (dist <= attacker->getKillDistance()) {
                            std::lock_guard<std::mutex> qLock(queueMutex);
                            fightQueue.push({attacker, defender});
                            queueCv.notify_one();
                        }
                    }
                }
            }
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(500)); 
    }
}


void Dungeon::battleLogic() {
    while (gameRunning) {
        FightEvent event;
        {
            std::unique_lock<std::mutex> lock(queueMutex);
            queueCv.wait(lock, [this] { return !fightQueue.empty() || !gameRunning; });

            if (!gameRunning && fightQueue.empty()) break;

            event = fightQueue.front();
            fightQueue.pop();
        }

        if (event.attacker->isAlive() && event.defender->isAlive()) {
            
            int attackRoll = rollDice();
            int defenseRoll = rollDice();

            if (attackRoll > defenseRoll) {
                event.defender->kill();
                
                std::string msg = event.attacker->getName() + " (" + event.attacker->getType() + 
                                  ") killed " + event.defender->getName() + " (" + event.defender->getType() + 
                                  ") [Roll: " + std::to_string(attackRoll) + " vs " + std::to_string(defenseRoll) + "]";
                
                {
                   std::lock_guard<std::mutex> ioLock(printMutex);
                   for (auto o : observers) o->onEvent(msg);
                }
            }
        }
    }
}


void Dungeon::printLogic() {
    while (gameRunning) {
        printMap();
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }
}

void Dungeon::printMap() {
    std::shared_lock<std::shared_mutex> lock(npcMutex);
    std::lock_guard<std::mutex> ioLock(printMutex);

    std::cout << "\n--- MAP (" << MAP_SIZE << "x" << MAP_SIZE << ") ---\n";
    
    int aliveCount = 0;
    for (const auto& npc : npcs) {
        if (npc->isAlive()) {
            std::cout << npc->getType() << " " << npc->getName() 
                      << " at (" << npc->getPosition().getX() << ", " << npc->getPosition().getY() << ")\n";
            aliveCount++;
        }
    }
    std::cout << "Total Alive: " << aliveCount << "\n";
    std::cout << "-----------------------\n";
}

void Dungeon::run(int durationSeconds) {
    gameRunning = true;

    threads.emplace_back(&Dungeon::movementLogic, this);
    threads.emplace_back(&Dungeon::battleLogic, this);
    threads.emplace_back(&Dungeon::printLogic, this);

    std::this_thread::sleep_for(std::chrono::seconds(durationSeconds));

    gameRunning = false;
    queueCv.notify_all();
    
    for (auto& t : threads) {
        if (t.joinable()) t.join();
    }

    {
        std::lock_guard<std::mutex> ioLock(printMutex);
        std::cout << "\n=== GAME OVER ===\n";
        std::cout << "Survivors:\n";
        for (const auto& npc : npcs) {
            if (npc->isAlive()) {
                std::cout << npc->getName() << " (" << npc->getType() << ")\n";
            }
        }
    }
}