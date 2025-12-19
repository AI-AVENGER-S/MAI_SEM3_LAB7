#pragma once
#include <vector>
#include <memory>
#include <thread>
#include <mutex>
#include <shared_mutex>
#include <atomic>
#include <queue>
#include <condition_variable>

#include "npc.hpp"
#include "observer.hpp"

struct FightEvent {
    std::shared_ptr<NPC> attacker;
    std::shared_ptr<NPC> defender;
};

class Dungeon {
public:
    Dungeon();
    ~Dungeon();

    void addNPC(std::shared_ptr<NPC> npc);
    void addObserver(IObserver* observer);

    void run(int durationSeconds);

private:
    void movementLogic();
    void battleLogic();
    void printLogic();

    void printMap();
    int rollDice();

    std::vector<std::shared_ptr<NPC>> npcs;
    std::vector<IObserver*> observers;

    std::shared_mutex npcMutex;

    std::queue<FightEvent> fightQueue;
    std::mutex queueMutex;
    std::condition_variable queueCv;

    std::atomic<bool> gameRunning{false};
    std::vector<std::thread> threads;

    const int MAP_SIZE = 100;
};