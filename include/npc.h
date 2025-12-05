#ifndef NPC_H
#define NPC_H

#include <memory>
#include <string>
#include <cmath>

enum class NPCType {
    SLAVER,    // Работорговец
    DRUID,     // Друид
    ORC        // Орк
};

class Visitor;

class NPC {
protected:
    std::string name;
    int x, y;
    bool alive;
    NPCType type;
    
public:
    NPC(NPCType type, const std::string& name, int x, int y);
    virtual ~NPC() = default;
    
    virtual void accept(Visitor& visitor) = 0;
    
    std::string getName() const { return name; }
    NPCType getType() const { return type; }
    int getX() const { return x; }
    int getY() const { return y; }
    bool isAlive() const { return alive; }
    void kill() { alive = false; }
    
    double distanceTo(const std::shared_ptr<NPC>& other) const {
        int dx = x - other->x;
        int dy = y - other->y;
        return std::sqrt(dx*dx + dy*dy);
    }
    
    virtual std::string getTypeString() const = 0;
};

class Slaver : public NPC {
public:
    Slaver(const std::string& name, int x, int y);
    void accept(Visitor& visitor) override;
    std::string getTypeString() const override { return "Работорговец"; }
};

class Druid : public NPC {
public:
    Druid(const std::string& name, int x, int y);
    void accept(Visitor& visitor) override;
    std::string getTypeString() const override { return "Друид"; }
};

class Orc : public NPC {
public:
    Orc(const std::string& name, int x, int y);
    void accept(Visitor& visitor) override;
    std::string getTypeString() const override { return "Орк"; }
};

#endif // NPC_H