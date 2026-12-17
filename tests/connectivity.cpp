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
using namespace megaspan::connectivity;
void require(bool x,const char* s){if(!x)throw std::runtime_error(s);}
Snapshot fixture(){
    Snapshot s;
    for(int i=1;i<=8;++i)s.nodes.push_back({i,i==1||i==8});
    for(int i=1;i<8;++i)s.edges.push_back({100+i,i,i+1});
    return s;
}
void pass(bool ok,const char* name){require(ok,name);std::cout<<"PASS "<<name<<'\n';}
void tests(){
    auto s=fixture();auto p=partition(s,{});
    pass(p.detached.empty()&&p.anchored==Groups{{1,2,3,4,5,6,7,8}},"intact chain");
    p=partition(s,{102,104,105});
    pass(p.anchored==Groups{{1,2},{6,7,8}}&&p.detached==Groups{{3,4},{5}},"compound and singleton detached islands");
    p=partition(s,{101,107});pass(p.detached==Groups{{2,3,4,5,6,7}},"whole deck island");
    p=partition(s,{104});pass(p.detached.empty()&&p.anchored.size()==2,"two independently anchored sides");
    auto reverse=s;std::reverse(reverse.nodes.begin(),reverse.nodes.end());std::reverse(reverse.edges.begin(),reverse.edges.end());
    auto a=partition(s,{102,104,105}),b=partition(reverse,{105,102,104});
    pass(a.detached==b.detached&&a.anchored==b.anchored,"ordering independence");
    s.edges.push_back({200,2,6});s.edges.push_back({201,3,6});
    p=partition(s,{102,104,105});pass(p.detached==Groups{{5}},"alternate path retains support");
    s.nodes.push_back({9,false});p=partition(s,{});pass(p.detached==Groups{{9}},"isolated unsupported node");
    auto rejects=[](Snapshot v,std::vector<int> c){try{partition(v,c);}catch(const std::runtime_error&){return true;}return false;};
    pass(rejects(s,{999})&&rejects(s,{101,101}),"unknown and duplicate cuts");
    auto bad=s;bad.nodes.push_back(bad.nodes[0]);pass(rejects(bad,{}),"duplicate node");
    bad=s;bad.edges.push_back({300,1,99});pass(rejects(bad,{}),"unknown endpoint");
    bad=s;bad.edges.push_back(bad.edges[0]);pass(rejects(bad,{}),"duplicate edge");
    bad=s;bad.edges.push_back({300,1,1});pass(rejects(bad,{}),"self edge");
    Snapshot large;for(int i=1;i<=10000;++i){large.nodes.push_back({i,i==1});if(i>1)large.edges.push_back({i,i-1,i});}
    auto t=std::chrono::steady_clock::now();p=partition(large,{5001});
    auto ms=std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-t).count();
    pass(p.anchored.size()==1&&p.anchored[0].size()==5000&&p.detached.size()==1&&p.detached[0].size()==5000,"10000 node graph");
    std::cout<<"Graph-only elapsed "<<ms<<" ms\n";
}
void groups(const Groups& g){
    std::cout<<"[";for(size_t i=0;i<g.size();++i){if(i)std::cout<<",";std::cout<<"[";for(size_t j=0;j<g[i].size();++j){if(j)std::cout<<",";std::cout<<g[i][j];}std::cout<<"]";}std::cout<<"]";
}
int main(int argc,char** argv){
    try{
        if(argc==2&&std::string(argv[1])=="--test"){tests();return 0;}
        require(argc==2,"usage: island_solver revision");
        std::string v=argv[1];int rev=0;auto [end,ec]=std::from_chars(v.data(),v.data()+v.size(),rev);
        require(ec==std::errc{}&&end==v.data()+v.size()&&rev>0&&rev<=1000000,"revision");
        auto p=partition(fixture(),{102,104,105});
        std::cout<<"{\"schema\":1,\"revision\":"<<rev<<",\"cuts\":[102,104,105],\"anchored\":";groups(p.anchored);
        std::cout<<",\"detached\":";groups(p.detached);std::cout<<"}\n";return 0;
    }catch(const std::exception& e){std::cerr<<"FAIL "<<e.what()<<'\n';return 1;}
}
