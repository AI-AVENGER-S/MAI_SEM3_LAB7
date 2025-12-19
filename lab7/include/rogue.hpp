#pragma once
#include "npc.hpp"

class Rogue : public NPC {
public:
    Rogue(const std::string& name, const Point& pos);
    std::string getType() const override;
    
    int getMoveDistance() const override { return 10; }
    int getKillDistance() const override { return 10; }
    
    bool canKill(const NPC& other) const override;
    void accept(Visitor& v, NPC& other) override;
};