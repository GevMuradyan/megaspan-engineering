#pragma once
#include <vector>
namespace megaspan::connectivity {
struct Node{int id;bool anchor;};
struct Edge{int id,a,b;};
using Groups=std::vector<std::vector<int>>;
struct Snapshot{std::vector<Node> nodes;std::vector<Edge> edges;};
struct Partition{Groups anchored,detached;};
Partition partition(const Snapshot&,const std::vector<int>&);
}
