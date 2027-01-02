// std::map<std::string, std::vector<std::string>>'s search with a hint, for the one map that this unit fills. The text is the
// C++ library's own (MSVC 14.28, <xtree>, _Tree::_Find_hint and _Find_lower_bound); the link step found a single map behind
// "this" and reads its head straight from the global.
// iblis: std:c++17
#include <map>
#include <string>
#include <vector>

typedef std::pair<const std::string, std::vector<std::string>> Value;
typedef std::_Tree_val<std::_Tree_simple_types<Value>> TreeValue;
typedef std::_Tree_node<Value, void*> Node;
typedef std::_Tree_unchecked_const_iterator<TreeValue, std::_Iterator_base0> UncheckedIterator;
typedef std::_Tree_find_hint_result<Node*> HintResult;
typedef std::_Tree_find_result<Node*> FindResult;

extern Node* g_0000000141DCE7F0;   // 0x0000000141DCE7F0
// iblis: differs the map's first field, its head, under the C++ library's own node type

static __forceinline bool Less(const std::string& tLeft, const std::string& tRight) { return tLeft < tRight; }

static __forceinline FindResult FindLowerBound(const std::string& tKey)
{
    FindResult tResult{ { g_0000000141DCE7F0->_Parent, std::_Tree_child::_Right }, g_0000000141DCE7F0};
    Node* pTry = tResult._Location._Parent;
    while (!pTry->_Isnil)
    {
        tResult._Location._Parent = pTry;
        if (Less(pTry->_Myval.first, tKey))
        {
            tResult._Location._Child = std::_Tree_child::_Right;
            pTry = pTry->_Right;
        }
        else
        {
            tResult._Location._Child = std::_Tree_child::_Left;
            tResult._Bound = pTry;
            pTry = pTry->_Left;
        }
    }
    return tResult;
}

static __forceinline bool IsDuplicate(Node* const pBound, const std::string& tKey)
{
    return !pBound->_Isnil && !Less(tKey, pBound->_Myval.first);
}

static __forceinline HintResult Hint(Node* const pParent, std::_Tree_child eChild, bool bDuplicate) { return { { pParent, eChild }, bDuplicate }; }

struct Map_1414412D0
{
    Node* pHead;
    unsigned long long nSize;
    HintResult FindHint(Node* const pHint, const std::string& tKey) const;
};

// 0x00000001414412D0
HintResult Map_1414412D0::FindHint(Node* const pHint, const std::string& tKey) const
{
    // The link step knew that every caller passes this one map; nothing is compiled for it.
    if (&this->pHead != &g_0000000141DCE7F0) __assume(0);
    Node* const pTop = g_0000000141DCE7F0;
    if (pHint->_Isnil)
    {
        if (pTop->_Parent->_Isnil || Less(pTop->_Right->_Myval.first, tKey))
            return { {pTop->_Right, std::_Tree_child::_Right}, false };
    }
    else if (pHint == pTop->_Left)
    {
        if (Less(tKey, pHint->_Myval.first))
            return { {pHint, std::_Tree_child::_Left}, false };
    }
    else if (Less(tKey, pHint->_Myval.first))
    {
        Node* const pPrev = (--(UncheckedIterator(pHint, nullptr)))._Ptr;
        if (Less(pPrev->_Myval.first, tKey))
        {
            if (pPrev->_Right->_Isnil)
                return { {pPrev, std::_Tree_child::_Right}, false};
            else
                return { {pHint, std::_Tree_child::_Left}, false};
        }
    }
    else if (Less(pHint->_Myval.first, tKey))
    {
        Node* const pNext = (++(UncheckedIterator(pHint, nullptr)))._Ptr;
        if (pNext->_Isnil || Less(tKey, pNext->_Myval.first))
        {
            if (pHint->_Right->_Isnil)
                return { {pHint, std::_Tree_child::_Right}, false};
            else
                return { {pNext, std::_Tree_child::_Left}, false};
        }
    }
    else
    {
        return { {pHint, std::_Tree_child::_Right}, true };
    }

    const FindResult tLocation = FindLowerBound(tKey);
    if (IsDuplicate(tLocation._Bound, tKey))
        return { {tLocation._Bound, std::_Tree_child::_Unused}, true };
    return {tLocation._Location, false};
}
