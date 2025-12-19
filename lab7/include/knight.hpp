#pragma once
#include "npc.hpp"

class Knight : public NPC {
public:
    Knight(const std::string& name, const Point& pos);
    std::string getType() const override;

    int getMoveDistance() const override { return 30; }
    int getKillDistance() const override { return 10; }

    bool canKill(const NPC& other) const override;
    void accept(Visitor& v, NPC& other) override;
};