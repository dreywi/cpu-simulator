#pragma once
#include "simulator.h"
#include <map>
#include <memory>
#include <string>
#include <vector>

// Интерфейс команды (паттерн Command)
class ICommand {
public:
    virtual ~ICommand() = default;
    virtual void        execute(const std::vector<std::string>& args) = 0;
    virtual std::string help() const = 0;
};

class CLI {
public:
    explicit CLI(Simulator& sim);
    void run();
    void dispatch(const std::string& line);

private:
    Simulator& sim_;
    std::map<std::string, std::unique_ptr<ICommand>> commands_;

    void registerAll();
    void printHelp() const;
    std::string readLine(const std::string& prompt) const;
};
