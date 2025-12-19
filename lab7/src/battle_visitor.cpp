#include "battle_visitor.hpp"
#include <cmath>
#include <iostream>
#include "npc.hpp"
#include "elf.hpp"
#include "knight.hpp"
#include "rogue.hpp"

BattleVisitor::BattleVisitor(double range) : attackRange(range) {}

void BattleVisitor::addObserver(IObserver* obs) {
    observers.push_back(obs);
}

void BattleVisitor::notify(const std::string& msg) {
    for (auto* o : observers)
        o->onEvent(msg);
}

BattleResult BattleVisitor::resolve(NPC& A, NPC& B) {
    BattleResult result;

    // Теперь метод distanceTo есть в NPC, ошибка уйдет
    if (A.distanceTo(B) > attackRange)
        return result;

    // ИСПРАВЛЕНИЕ: kills -> canKill
    bool aKills = A.canKill(B);
    bool bKills = B.canKill(A);

    if (aKills && bKills) {
        result.dead1 = &A;
        result.dead2 = &B;
        notify(A.getName() + " and " + B.getName() + " killed each other");
    } else if (aKills) {
        result.dead2 = &B;
        notify(A.getName() + " killed " + B.getName());
    } else if (bKills) {
        result.dead1 = &A;
        notify(B.getName() + " killed " + A.getName());
    }

    return result;
}

void BattleVisitor::visit(Rogue& attacker, NPC& defender) {
    resolve(attacker, defender);
}

void BattleVisitor::visit(Knight& attacker, NPC& defender) {
    resolve(attacker, defender);
}

void BattleVisitor::visit(Elf& attacker, NPC& defender) {
    resolve(attacker, defender);
}