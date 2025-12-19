#pragma once
#include "npc.hpp"

class Elf : public NPC {
public:
    Elf(const std::string& name, const Point& pos);
    std::string getType() const override;

    int getMoveDistance() const override { return 10; }
    int getKillDistance() const override { return 50; }

    bool canKill(const NPC& other) const override;
    void accept(Visitor& v, NPC& other) override;
};