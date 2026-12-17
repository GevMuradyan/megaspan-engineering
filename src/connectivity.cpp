#include <algorithm>
#include <chrono>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>
#include <set>
#include <unordered_map>
#include <unordered_set>
#include <charconv>
#include "megaspan/connectivity.hpp"
namespace megaspan::connectivity {
void require(bool ok,const char* why){if(!ok)throw std::runtime_error(why);}
Partition partition(const Snapshot& s,const std::vector<int>& cuts){
    require(!s.nodes.empty()&&s.nodes.size()<=100000&&s.edges.size()<=300000,"graph budget");
    std::unordered_map<int,size_t> index;
    for(size_t i=0;i<s.nodes.size();++i)require(s.nodes[i].id>0&&index.emplace(s.nodes[i].id,i).second,"node ID");
    std::unordered_set<int> removed,known;
    for(int id:cuts)require(removed.insert(id).second,"duplicate cut");
    std::vector<std::vector<size_t>> adjacency(s.nodes.size());
    for(auto e:s.edges){
        require(e.id>0&&known.insert(e.id).second&&e.a!=e.b&&index.contains(e.a)&&index.contains(e.b),"edge");
        if(removed.contains(e.id))continue;
        auto a=index.at(e.a),b=index.at(e.b);
        adjacency[a].push_back(b);adjacency[b].push_back(a);
    }
    for(int id:removed)require(known.contains(id),"unknown cut");
    std::vector<bool> seen(s.nodes.size());
    Partition out;
    for(size_t root=0;root<s.nodes.size();++root){
        if(seen[root])continue;
        std::vector<size_t> queue{root};seen[root]=true;
        std::vector<int> ids;bool anchor=false;
        for(size_t i=0;i<queue.size();++i){
            auto u=queue[i];ids.push_back(s.nodes[u].id);anchor|=s.nodes[u].anchor;
            for(auto v:adjacency[u])if(!seen[v]){seen[v]=true;queue.push_back(v);}
        }
        std::sort(ids.begin(),ids.end());
        (anchor?out.anchored:out.detached).push_back(std::move(ids));
    }
    std::sort(out.anchored.begin(),out.anchored.end());std::sort(out.detached.begin(),out.detached.end());
    return out;
}
}
