// The constructor of the one std::map<std::string, std::vector<std::string>> that this unit fills from a list. The text follows the
// C++ library's own (MSVC 14.28, <xtree>: the constructor from an initializer_list, _Emplace_hint and _Tree_temp_node); the link
// step found a single map behind "this".
#include "D2R/Allocator.h"

struct String_141440F20
{
    union
    {
        char* pData;
        char aBuffer[0x10];
    };
    unsigned long long nSize;       // 0x10
    unsigned long long nCapacity;   // 0x18
};
struct StringVector_141440F20
{
    String_141440F20* pFirst;
    String_141440F20* pLast;
    String_141440F20* pEnd;
};
struct Value_141440F20
{
    String_141440F20 tKey;              // 0x00
    StringVector_141440F20 tValues;     // 0x20
};
struct Node_141440F20
{
    Node_141440F20* pLeft;
    Node_141440F20* pParent;
    Node_141440F20* pRight;
    char nColor;
    char bIsNil;
    Value_141440F20 tValue;             // 0x20
};
struct TreeId_141440F20
{
    Node_141440F20* pParent;
    int eChild;
};
struct HintResult_141440F20
{
    TreeId_141440F20 tLocation;
    bool bDuplicate;
};
struct List_141440F20
{
    const Value_141440F20* pFirst;
    const Value_141440F20* pLast;
};
struct Map_1414412D0;
Node_141440F20* sub_0000000141309F00(Map_1414412D0* pTree, TreeId_141440F20 tLocation, Node_141440F20* pNew);   // 0x0000000141309F00
struct Map_1414412D0
{
    Node_141440F20* pHead;
    unsigned long long nSize;

    HintResult_141440F20 FindHint(Node_141440F20* const pHint, const String_141440F20& tKey) const;   // 0x00000001414412D0
    // iblis: differs its own unit has the C++ library's types
    __forceinline Node_141440F20* InsertNode(const TreeId_141440F20 tLocation, Node_141440F20* const pNew) { return sub_0000000141309F00(this, tLocation, pNew); }
    __forceinline Node_141440F20* InsertNode2(const TreeId_141440F20& tLocation, Node_141440F20* const pNew) { return sub_0000000141309F00(this, tLocation, pNew); }
    __forceinline void EmplaceHint(Node_141440F20* pHint, const Value_141440F20& tValue, HintResult_141440F20& tOuter);
    __forceinline HintResult_141440F20 Find(Node_141440F20* const pHint, const String_141440F20& tKey) const { return FindHint(pHint, tKey); }
    __forceinline void FindInto(HintResult_141440F20* pOut, Node_141440F20* const pHint, const String_141440F20& tKey) const { *pOut = FindHint(pHint, tKey); }
};

extern Map_1414412D0 g_0000000141DCE7F0;   // 0x0000000141DCE7F0
// iblis: differs the whole map; other units need only its head

void sub_0000000140B46FA0(void* pMember, const void* pSource);   // 0x0000000140B46FA0
void sub_0000000141440E60(StringVector_141440F20* pThis, const StringVector_141440F20* pSource);   // 0x0000000141440E60
void sub_00000001412DD530(String_141440F20* pFirst, String_141440F20* pLast);   // 0x00000001412DD530
void sub_0000000140752EC0(void* pMemory, unsigned long long nBytes) noexcept;   // 0x0000000140752EC0
[[noreturn]] void sub_0000000141307F90();   // 0x0000000141307F90

static __forceinline void DestroyVector(StringVector_141440F20* p)
{
    if (p->pFirst)
    {
        sub_00000001412DD530(p->pFirst, p->pLast);
        sub_0000000140752EC0(p->pFirst, (p->pEnd - p->pFirst) * sizeof(String_141440F20));
        p->pFirst = nullptr;
        p->pLast = nullptr;
        p->pEnd = nullptr;
    }
}
static __forceinline void DestroyString(String_141440F20* p)
{
    if (p->nCapacity >= 0x10)
        sub_0000000140752EC0(p->pData, p->nCapacity + 1);
    p->nSize = 0;
    p->nCapacity = 15;
    p->aBuffer[0] = 0;
}

static __forceinline HintResult_141440F20 Copy(const HintResult_141440F20& t) { return t; }
static __forceinline HintResult_141440F20 ByValue(HintResult_141440F20 t) { return t; }
static __forceinline void Assign(HintResult_141440F20& a, const HintResult_141440F20& b) { a = b; }

__forceinline void Map_1414412D0::EmplaceHint(Node_141440F20* pHint, const Value_141440F20& tValue, HintResult_141440F20& tOuter)
{
    Node_141440F20* const pTop = pHead;
    Node_141440F20* const pNew = static_cast<Node_141440F20*>(GetAllocator()->Allocate(sizeof(Node_141440F20), 16));
    sub_0000000140B46FA0(&pNew->tValue.tKey, &tValue.tKey);
    sub_0000000141440E60(&pNew->tValue.tValues, &tValue.tValues);
    pNew->pLeft = pTop;
    pNew->pParent = pTop;
    pNew->pRight = pTop;
    pNew->nColor = 0;
    pNew->bIsNil = 0;
    HintResult_141440F20 tResult;
    FindInto(&tResult, pHint, pNew->tValue.tKey);
    if (tResult.bDuplicate)
    {
        DestroyVector(&pNew->tValue.tValues);
        DestroyString(&pNew->tValue.tKey);
        sub_0000000140752EC0(pNew, sizeof(Node_141440F20));
        return;
    }
    if (nSize == 0x2E8BA2E8BA2E8BAull)
        sub_0000000141307F90();
    sub_0000000141309F00(this, tResult.tLocation, pNew);
}

// 0x0000000141440F20
// A constructor; written as a function because the link step made it return the one map's address and not "this".
Map_1414412D0* sub_0000000141440F20(Map_1414412D0* pThis, List_141440F20 tList)
{
    g_0000000141DCE7F0.pHead = nullptr;
    g_0000000141DCE7F0.nSize = 0;
    Node_141440F20* const pTop = static_cast<Node_141440F20*>(GetAllocator()->Allocate(sizeof(Node_141440F20), 16));
    pTop->pLeft = pTop;
    pTop->pParent = pTop;
    pTop->pRight = pTop;
    pTop->nColor = 1;
    pTop->bIsNil = 1;
    g_0000000141DCE7F0.pHead = pTop;
    HintResult_141440F20 tOuter; const List_141440F20 tRange = tList;
    for (const Value_141440F20* p = tRange.pFirst; p != tRange.pLast; ++p)
        g_0000000141DCE7F0.EmplaceHint(pTop, *p, tOuter);
    return &g_0000000141DCE7F0;
}
