#include "PathFinder.hpp"
#include "Heuristic.hpp"

class BestFirstSearch : public Pathfinder{
    protected:
        const Heuristic* heuristic_;
    public:
        BestFirstSearch(const Heuristic* h) : heuristic_(h) {}
};

class AStar : public BestFirstSearch{
    public:
        AStar(const Heuristic*h) : BestFirstSearch(h){}
        PathResult solve(const Board& board) override;
};

class GBFS : public BestFirstSearch {
    public:
        GBFS(const Heuristic*h) : BestFirstSearch(h){}
        PathResult solve(const Board& board) override;
};

class UCS : public BestFirstSearch {
    public:
        UCS() : BestFirstSearch(nullptr){}
        PathResult solve(const Board& board) override;
};