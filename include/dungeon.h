#ifndef DUNGEON_H
#define DUNGEON_H

#include "npc.h"
#include "npc_factory.h"
#include "observer.h"
#include "visitor.h"
#include <vector>
#include <memory>
#include <string>
#include <fstream>

class DungeonEditor {
private:
    std::vector<std::shared_ptr<NPC>> npcs;
    std::vector<std::shared_ptr<Observer>> observers;
    
    void notifyObservers(const std::string& message) {
        for (auto& observer : observers) {
            observer->update(message);
        }
    }
    
public:
    void addNPC(NPCType type, const std::string& name, int x, int y) {
        // Проверка координат
        if (x < 0 || x > 500 || y < 0 || y > 500) {
            throw std::invalid_argument("Координаты должны быть в диапазоне 0-500");
        }
        
        auto npc = NPCFactory::createNPC(type, name, x, y);
        npcs.push_back(npc);
        notifyObservers("Добавлен NPC: " + name + " (" + npc->getTypeString() + ")");
    }
    
    void saveToFile(const std::string& filename) {
        std::ofstream file(filename);
        if (!file.is_open()) {
            throw std::runtime_error("Не удалось открыть файл для записи");
        }
        
        for (const auto& npc : npcs) {
            if (npc->isAlive()) {
                file << NPCFactory::saveToString(npc) << std::endl;
            }
        }
        
        file.close();
        notifyObservers("Сохранено в файл: " + filename);
    }
    
    void loadFromFile(const std::string& filename) {
        std::ifstream file(filename);
        if (!file.is_open()) {
            throw std::runtime_error("Не удалось открыть файл для чтения");
        }
        
        npcs.clear();
        std::string line;
        
        while (std::getline(file, line)) {
            if (!line.empty()) {
                auto npc = NPCFactory::loadFromString(line);
                if (npc) {
                    npcs.push_back(npc);
                }
            }
        }
        
        file.close();
        notifyObservers("Загружено из файла: " + filename);
    }
    
    void printAllNPCs() const {
        std::cout << "\n=== Список NPC ===\n";
        for (const auto& npc : npcs) {
            if (npc->isAlive()) {
                std::cout << npc->getTypeString() << " '" << npc->getName() 
                          << "' - координаты: (" << npc->getX() << ", " 
                          << npc->getY() << ")\n";
            }
        }
        std::cout << "==================\n";
    }
    
    void battleMode(double range) {
        notifyObservers("Запущен боевой режим с дальностью: " + std::to_string(range));
        
        // BattleVisitor определен ниже
        class BattleVisitor : public Visitor {
        private:
            std::shared_ptr<NPC> attacker;
            double battleRange;
            DungeonEditor* dungeon;
            
        public:
            BattleVisitor(std::shared_ptr<NPC> attacker, double range, DungeonEditor* dungeon)
                : attacker(attacker), battleRange(range), dungeon(dungeon) {}
            
            void visit(Slaver& slaver) override {
                // Работорговец убивает друидов (проверяется в visit(Druid&))
                // Для других типов - не атакует
            }
            
            void visit(Druid& druid) override {
                // Друид никого не атакует
            }
            
            void visit(Orc& orc) override {
                // Орк убивает всех
                if (attacker->distanceTo(std::make_shared<Orc>(orc)) <= battleRange) {
                    orc.kill();
                    dungeon->notifyObservers(attacker->getName() + " (" + attacker->getTypeString() + 
                                            ") убил " + orc.getName() + " (" + orc.getTypeString() + ")");
                }
            }
        };
        
        // Внутренний класс для обработки друидов работорговцами
        class SlaverAttackVisitor : public Visitor {
        private:
            std::shared_ptr<NPC> attacker;
            double battleRange;
            DungeonEditor* dungeon;
            
        public:
            SlaverAttackVisitor(std::shared_ptr<NPC> attacker, double range, DungeonEditor* dungeon)
                : attacker(attacker), battleRange(range), dungeon(dungeon) {}
            
            void visit(Slaver& slaver) override {}
            
            void visit(Druid& druid) override {
                // Работорговец убивает друидов
                if (attacker->distanceTo(std::make_shared<Druid>(druid)) <= battleRange) {
                    druid.kill();
                    dungeon->notifyObservers(attacker->getName() + " (" + attacker->getTypeString() + 
                                            ") убил " + druid.getName() + " (" + druid.getTypeString() + ")");
                }
            }
            
            void visit(Orc& orc) override {}
        };
        
        // Основной цикл сражения
        for (size_t i = 0; i < npcs.size(); i++) {
            if (!npcs[i]->isAlive()) continue;
            
            for (size_t j = 0; j < npcs.size(); j++) {
                if (i == j || !npcs[j]->isAlive()) continue;
                
                double dist = npcs[i]->distanceTo(npcs[j]);
                if (dist <= range) {
                    // Орк атакует всех
                    if (npcs[i]->getType() == NPCType::ORC) {
                        BattleVisitor visitor(npcs[i], range, this);
                        npcs[j]->accept(visitor);
                    }
                    // Работорговец атакует друидов
                    else if (npcs[i]->getType() == NPCType::SLAVER && 
                             npcs[j]->getType() == NPCType::DRUID) {
                        SlaverAttackVisitor visitor(npcs[i], range, this);
                        npcs[j]->accept(visitor);
                    }
                }
            }
        }
        
        // Удаляем мертвых NPC
        auto it = std::remove_if(npcs.begin(), npcs.end(),
            [](const std::shared_ptr<NPC>& npc) { return !npc->isAlive(); });
        npcs.erase(it, npcs.end());
        
        notifyObservers("Боевой режим завершен. Осталось NPC: " + std::to_string(npcs.size()));
    }
    
    void addObserver(std::shared_ptr<Observer> observer) {
        observers.push_back(observer);
    }
    
    const std::vector<std::shared_ptr<NPC>>& getNPCs() const { return npcs; }
};

#endif // DUNGEON_H