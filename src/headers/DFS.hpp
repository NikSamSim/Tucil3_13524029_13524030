#include "PathFinder.hpp"
#include <stack>
#include <unordered_set>
class DFS : public Pathfinder {
    public:
         PathResult solve(const Board&) override;
};