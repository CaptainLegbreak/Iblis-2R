// iblis: std:c++17
// std::map<std::string, ...>::_Find_lower_bound on the global map at 0x141EBDAC8 (LTCG propagated `this`).
#include <map>
#include <string>

struct NameMap_1414CF760 : std::map<std::string, void*>
{
    using std::map<std::string, void*>::_Find_lower_bound;
};

struct Tree_1415DBB80;
extern Tree_1415DBB80 g_0000000141EBDAC8;   // 0x0000000141EBDAC8
// iblis: differs the std::map itself (Tree_1415DBB80 elsewhere is a hand-written view of the same object); _Find_lower_bound needs the real class

struct Owner_1414CF760
{
    std::_Tree_find_result<NameMap_1414CF760::_Nodeptr> FindLowerBound(const std::string& sKey);
};

// 0x00000001414CF760
std::_Tree_find_result<NameMap_1414CF760::_Nodeptr> Owner_1414CF760::FindLowerBound(const std::string& sKey)
{
    return (*(NameMap_1414CF760*)&g_0000000141EBDAC8)._Find_lower_bound(sKey);
}
