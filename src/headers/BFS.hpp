#include "PathFinder.hpp"
#include <unordered_set>
class BFS : public Pathfinder {
    public:
        PathResult solve(const Board&) override;
};