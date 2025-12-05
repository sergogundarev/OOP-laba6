#ifndef VISITOR_H
#define VISITOR_H

class Slaver;
class Druid;
class Orc;

class Visitor {
public:
    virtual ~Visitor() = default;
    virtual void visit(Slaver& slaver) = 0;
    virtual void visit(Druid& druid) = 0;
    virtual void visit(Orc& orc) = 0;
};

#endif // VISITOR_H