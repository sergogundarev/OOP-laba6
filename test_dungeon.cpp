#include <gtest/gtest.h>
#include "dungeon.h"
#include <filesystem>

class TestObserver : public Observer {
public:
    std::vector<std::string> messages;
    
    void update(const std::string& message) override {
        messages.push_back(message);
    }
};

TEST(DungeonTest, AddNPC) {
    DungeonEditor editor;
    
    // Добавляем наблюдателя для тестирования
    auto testObserver = std::make_shared<TestObserver>();
    editor.addObserver(testObserver);
    
    editor.addNPC(NPCType::ORC, "Гром", 100, 100);
    editor.addNPC(NPCType::DRUID, "Лесной", 200, 200);
    editor.addNPC(NPCType::SLAVER, "Торговец", 300, 300);
    
    editor.printAllNPCs();
    
    // Проверяем, что NPC добавлены
    EXPECT_TRUE(testObserver->messages.size() >= 3);
}

TEST(DungeonTest, InvalidCoordinates) {
    DungeonEditor editor;
    
    EXPECT_THROW(editor.addNPC(NPCType::ORC, "Тест", 600, 600), std::invalid_argument);
    EXPECT_THROW(editor.addNPC(NPCType::ORC, "Тест", -10, 100), std::invalid_argument);
}

TEST(DungeonTest, SaveAndLoad) {
    DungeonEditor editor1;
    editor1.addNPC(NPCType::ORC, "Орк1", 50, 50);
    editor1.addNPC(NPCType::DRUID, "Друид1", 150, 150);
    
    const std::string testFile = "test_save.txt";
    editor1.saveToFile(testFile);
    
    DungeonEditor editor2;
    editor2.loadFromFile(testFile);
    
    // Проверяем, что файл был создан
    EXPECT_TRUE(std::filesystem::exists(testFile));
    
    // Очищаем тестовый файл
    std::filesystem::remove(testFile);
}

TEST(DungeonTest, BattleMode) {
    DungeonEditor editor;
    
    // Создаем NPC близко друг к другу
    editor.addNPC(NPCType::ORC, "Орк1", 100, 100);
    editor.addNPC(NPCType::ORC, "Орк2", 105, 105);  // Близко к первому
    editor.addNPC(NPCType::DRUID, "Друид1", 400, 400);  // Далеко
    
    // Запускаем бой с большой дальностью
    editor.battleMode(50.0);
    
    // Орки должны атаковать друг друга
    // Результат непредсказуем (может погибнуть один или оба)
}

TEST(NPCTest, DistanceCalculation) {
    auto npc1 = NPCFactory::createNPC(NPCType::ORC, "Тест1", 0, 0);
    auto npc2 = NPCFactory::createNPC(NPCType::DRUID, "Тест2", 3, 4);
    
    // Расстояние должно быть 5 (по теореме Пифагора)
    EXPECT_DOUBLE_EQ(npc1->distanceTo(npc2), 5.0);
}

TEST(NPCTest, FactoryMethods) {
    auto npc = NPCFactory::createNPC(NPCType::SLAVER, "Работорг", 10, 20);
    EXPECT_EQ(npc->getType(), NPCType::SLAVER);
    EXPECT_EQ(npc->getName(), "Работорг");
    EXPECT_EQ(npc->getX(), 10);
    EXPECT_EQ(npc->getY(), 20);
    EXPECT_TRUE(npc->isAlive());
    
    // Тестируем сохранение/загрузку
    std::string saved = NPCFactory::saveToString(npc);
    auto loaded = NPCFactory::loadFromString(saved);
    
    EXPECT_EQ(loaded->getType(), npc->getType());
    EXPECT_EQ(loaded->getName(), npc->getName());
    EXPECT_EQ(loaded->getX(), npc->getX());
    EXPECT_EQ(loaded->getY(), npc->getY());
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}