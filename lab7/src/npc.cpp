#include "npc.hpp"
#include <algorithm>

NPC::NPC(std::string name, const Point& pos) : name(std::move(name)), position(pos) {}

std::string NPC::getName() const { return name; }

double NPC::distanceTo(const NPC& other) const {
    return position.distanceTo(other.getPosition());
}

Point NPC::getPosition() const { 
    return position; 
}

bool NPC::isAlive() const { return alive; }

void NPC::kill() { alive = false; }

void NPC::move(int shiftX, int shiftY, int maxX, int maxY) {
    if (!alive) return;

    int newX = position.getX() + shiftX;
    int newY = position.getY() + shiftY;

    newX = std::clamp(newX, 0, maxX);
    newY = std::clamp(newY, 0, maxY);

    position = Point(newX, newY);
}