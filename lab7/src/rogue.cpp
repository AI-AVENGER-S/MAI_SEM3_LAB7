#include "rogue.hpp"
#include "visitor.hpp"

Rogue::Rogue(const std::string& name, const Point& pos) : NPC(name, pos) {}

std::string Rogue::getType() const { return "Rogue"; }

bool Rogue::canKill(const NPC& other) const {
    return other.getType() == "Elf";
}

void Rogue::accept(Visitor& v, NPC& other) {
}