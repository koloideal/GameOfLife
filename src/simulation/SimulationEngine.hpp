#pragma once

#include "core/Grid.hpp"
#include <SFML/System/Time.hpp>
#include <SFML/System/Clock.hpp>
#include <functional>
#include <memory>

class SimulationEngine
{
public:
    SimulationEngine(uint32_t width, uint32_t height);
    
    void start();
    void pause();
    void step();
    void reset();
    void clear();
    void clearGrid();
    
    bool isRunning() const;
    void setSpeed(int generationsPerSecond);
    int getSpeed() const;
    
    void setToroidal(bool toroidal);
    bool isToroidal() const;
    
    void update();
    
    Grid& getGrid();
    const Grid& getGrid() const;
    
    uint64_t getGeneration() const;
    uint32_t getAliveCount() const;
    
    void setOnGenerationCallback(std::function<void(uint64_t, uint32_t)> callback);
    
private:
    std::unique_ptr<Grid> currentGrid_;
    std::unique_ptr<Grid> initialGrid_;
    bool running_;
    bool toroidal_;
    int speed_;
    uint64_t generation_;
    sf::Clock clock_;
    
    std::function<void(uint64_t, uint32_t)> onGenerationCallback_;
    
    void executeStep();
};
