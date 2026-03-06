#include "SimulationEngine.hpp"

SimulationEngine::SimulationEngine(uint32_t width, uint32_t height)
    : currentGrid_(std::make_unique<Grid>(width, height))
    , initialGrid_(std::make_unique<Grid>(width, height))
    , running_(false)
    , toroidal_(true)
    , speed_(10)
    , generation_(0)
{
}

void SimulationEngine::start()
{
    if (!running_)
    {
        running_ = true;
        clock_.restart();
    }
}

void SimulationEngine::pause()
{
    running_ = false;
}

void SimulationEngine::step()
{
    executeStep();
}

void SimulationEngine::reset()
{
    *currentGrid_ = *initialGrid_;
    generation_ = 0;
    
    if (onGenerationCallback_)
    {
        onGenerationCallback_(generation_, currentGrid_->countAliveCells());
    }
}

void SimulationEngine::clear()
{
    currentGrid_->clear();
    *initialGrid_ = *currentGrid_;
    generation_ = 0;
    
    if (onGenerationCallback_)
    {
        onGenerationCallback_(generation_, 0);
    }
}

void SimulationEngine::clearGrid()
{
    currentGrid_->clear();
    generation_ = 0;
    
    if (onGenerationCallback_)
    {
        onGenerationCallback_(generation_, 0);
    }
}

bool SimulationEngine::isRunning() const
{
    return running_;
}

void SimulationEngine::setSpeed(int generationsPerSecond)
{
    speed_ = generationsPerSecond;
}

int SimulationEngine::getSpeed() const
{
    return speed_;
}

void SimulationEngine::setToroidal(bool toroidal)
{
    toroidal_ = toroidal;
}

bool SimulationEngine::isToroidal() const
{
    return toroidal_;
}

void SimulationEngine::update()
{
    if (!running_)
        return;
    
    float interval = 1.0f / static_cast<float>(speed_);
    
    if (clock_.getElapsedTime().asSeconds() >= interval)
    {
        executeStep();
        clock_.restart();
    }
}

Grid& SimulationEngine::getGrid()
{
    return *currentGrid_;
}

const Grid& SimulationEngine::getGrid() const
{
    return *currentGrid_;
}

uint64_t SimulationEngine::getGeneration() const
{
    return generation_;
}

uint32_t SimulationEngine::getAliveCount() const
{
    return currentGrid_->countAliveCells();
}

void SimulationEngine::setOnGenerationCallback(std::function<void(uint64_t, uint32_t)> callback)
{
    onGenerationCallback_ = callback;
}

void SimulationEngine::executeStep()
{
    *currentGrid_ = currentGrid_->tick(toroidal_);
    ++generation_;
    
    if (onGenerationCallback_)
    {
        onGenerationCallback_(generation_, currentGrid_->countAliveCells());
    }
}
