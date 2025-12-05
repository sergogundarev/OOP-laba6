#include "npc.h"
#include "visitor.h"
#include <iostream>

NPC::NPC(NPCType type, const std::string& name, int x, int y) 
    : type(type), name(name), x(x), y(y), alive(true) {}

// Slaver implementation
Slaver::Slaver(const std::string& name, int x, int y) 
    : NPC(NPCType::SLAVER, name, x, y) {}

void Slaver::accept(Visitor& visitor) {
    visitor.visit(*this);
}

// Druid implementation
Druid::Druid(const std::string& name, int x, int y) 
    : NPC(NPCType::DRUID, name, x, y) {}

void Druid::accept(Visitor& visitor) {
    visitor.visit(*this);
}

// Orc implementation
Orc::Orc(const std::string& name, int x, int y) 
    : NPC(NPCType::ORC, name, x, y) {}

void Orc::accept(Visitor& visitor) {
    visitor.visit(*this);
}