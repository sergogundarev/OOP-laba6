#include "npc_factory.h"
#include "npc.h"
#include <memory>

std::shared_ptr<NPC> NPCFactory::createNPC(NPCType type, const std::string& name, int x, int y) {
    switch (type) {
        case NPCType::SLAVER:
            return std::make_shared<Slaver>(name, x, y);
        case NPCType::DRUID:
            return std::make_shared<Druid>(name, x, y);
        case NPCType::ORC:
            return std::make_shared<Orc>(name, x, y);
        default:
            return nullptr;
    }
}