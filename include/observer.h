#ifndef OBSERVER_H
#define OBSERVER_H

#include <string>
#include <iostream>
#include <fstream>

class Observer {
public:
    virtual void update(const std::string& message) = 0;
    virtual ~Observer() = default;
};

class ConsoleObserver : public Observer {
public:
    void update(const std::string& message) override {
        std::cout << "[LOG] " << message << std::endl;
    }
};

class FileObserver : public Observer {
private:
    std::ofstream logFile;
    
public:
    FileObserver(const std::string& filename = "log.txt") {
        logFile.open(filename, std::ios::app);
    }
    
    void update(const std::string& message) override {
        if (logFile.is_open()) {
            logFile << message << std::endl;
        }
    }
    
    ~FileObserver() {
        if (logFile.is_open()) {
            logFile.close();
        }
    }
};

#endif // OBSERVER_H