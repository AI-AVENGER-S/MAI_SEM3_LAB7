#include <gtest/gtest.h>
#include <memory>
#include <vector>
#include "npc.hpp"
#include "rogue.hpp"
#include "knight.hpp"
#include "elf.hpp"
#include "npc_factory.hpp"
#include "dungeon.hpp"

TEST(NPCTest, InteractionRules) {
    Rogue rogue("R", Point(0, 0));
    Elf elf("E", Point(0, 0));
    Knight knight("K", Point(0, 0));

    EXPECT_TRUE(rogue.canKill(elf));
    EXPECT_FALSE(rogue.canKill(knight));

    EXPECT_TRUE(elf.canKill(knight));
    EXPECT_FALSE(elf.canKill(rogue));

    EXPECT_TRUE(knight.canKill(rogue));
    EXPECT_FALSE(knight.canKill(elf));
}

TEST(NPCTest, MovementAndRangeParams) {
    Rogue rogue("R", Point(0, 0));
    Elf elf("E", Point(0, 0));
    Knight knight("K", Point(0, 0));

    EXPECT_EQ(rogue.getMoveDistance(), 10);
    EXPECT_EQ(knight.getMoveDistance(), 30);
    EXPECT_EQ(elf.getMoveDistance(), 10);

    EXPECT_EQ(rogue.getKillDistance(), 10);
    EXPECT_EQ(elf.getKillDistance(), 50);
}

TEST(FactoryTest, CreateNPC) {
    auto rogue = NPCFactory::create("Rogue", "John", 10, 10);
    auto knight = NPCFactory::create("Knight", "Arthur", 20, 20);
    auto elf = NPCFactory::create("Elf", "Legolas", 30, 30);

    ASSERT_NE(rogue, nullptr);
    ASSERT_NE(knight, nullptr);
    ASSERT_NE(elf, nullptr);

    EXPECT_EQ(rogue->getType(), "Rogue");
    EXPECT_EQ(knight->getName(), "Arthur");
    EXPECT_EQ(elf->getPosition().getX(), 30);
}

TEST(NPCTest, BoundaryMovement) {
    Rogue rogue("R", Point(95, 95));
    rogue.move(10, 10, 100, 100);
    
    EXPECT_LE(rogue.getPosition().getX(), 100);
    EXPECT_LE(rogue.getPosition().getY(), 100);
    
    rogue.move(-200, -200, 100, 100);
    EXPECT_GE(rogue.getPosition().getX(), 0);
    EXPECT_GE(rogue.getPosition().getY(), 0);
}

TEST(DungeonTest, MultithreadedBattleSim) {
    Dungeon dungeon;
    

    auto rogue = std::make_shared<Rogue>("Victim", Point(10, 10));
    auto knight = std::make_shared<Knight>("Killer", Point(11, 11));
    
    dungeon.addNPC(rogue);
    dungeon.addNPC(knight);

    EXPECT_NO_THROW(dungeon.run(1)); 
}