#ifndef NPC_FACTORY_H
#define NPC_FACTORY_H

#include "npc.h"
#include <memory>
#include <string>
#include <sstream>

class NPCFactory {
public:
    static std::shared_ptr<NPC> createNPC(NPCType type, const std::string& name, int x, int y);
    
    static std::shared_ptr<NPC> loadFromString(const std::string& data) {
        std::stringstream ss(data);
        std::string typeStr, name;
        int x, y;
        
        ss >> typeStr >> name >> x >> y;
        
        if (typeStr == "SLAVER") {
            return std::make_shared<Slaver>(name, x, y);
        } else if (typeStr == "DRUID") {
            return std::make_shared<Druid>(name, x, y);
        } else if (typeStr == "ORC") {
            return std::make_shared<Orc>(name, x, y);
        }
        
        return nullptr;
    }
    
    static std::string saveToString(const std::shared_ptr<NPC>& npc) {
        std::string typeStr;
        switch (npc->getType()) {
            case NPCType::SLAVER: typeStr = "SLAVER"; break;
            case NPCType::DRUID: typeStr = "DRUID"; break;
            case NPCType::ORC: typeStr = "ORC"; break;
        }
        
        return typeStr + " " + npc->getName() + " " + 
               std::to_string(npc->getX()) + " " + 
               std::to_string(npc->getY());
    }
};

#endif // NPC_FACTORY_H