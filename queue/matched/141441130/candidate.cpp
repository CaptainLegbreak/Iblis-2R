// iblis: std:c++17
// std::map<std::string, ...>::_Find_lower_bound on the global map at 0x141DCE7F0 (LTCG propagated `this`).
#include <map>
#include <string>

struct NameMap_141441130 : std::map<std::string, void*>
{
    using std::map<std::string, void*>::_Find_lower_bound;
};

struct Tree_14154D2B0;
extern Tree_14154D2B0 g_0000000141DCE7F0;   // 0x0000000141DCE7F0

struct Owner_141441130
{
    std::_Tree_find_result<NameMap_141441130::_Nodeptr> FindLowerBound(const std::string& sKey);
};

// 0x0000000141441130
std::_Tree_find_result<NameMap_141441130::_Nodeptr> Owner_141441130::FindLowerBound(const std::string& sKey)
{
    return (*(NameMap_141441130*)&g_0000000141DCE7F0)._Find_lower_bound(sKey);
}
