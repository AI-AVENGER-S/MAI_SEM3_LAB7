#pragma once
#include <iostream>
#include <memory>
#include <string>
#include <shared_mutex> // Для shared_lock (если нужно внутри NPC)
#include "point.hpp"
#include "visitor.hpp"

class NPC {
public:
    NPC(std::string name, const Point& pos);
    virtual ~NPC() = default;

    std::string getName() const;
    Point getPosition() const;
    double distanceTo(const NPC& other) const;
    
    bool isAlive() const;
    void kill();
    void move(int shiftX, int shiftY, int maxX, int maxY);

    virtual std::string getType() const = 0;
    virtual int getMoveDistance() const = 0;
    virtual int getKillDistance() const = 0;

    virtual bool canKill(const NPC& other) const = 0; 
    virtual void accept(Visitor& v, NPC& other) = 0;

private:
    std::string name;
    Point position;
    bool alive{true};
    
    mutable std::shared_mutex mtx; 
};