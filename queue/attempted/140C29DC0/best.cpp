// iblis: std:c++17
// Finds a level's node in the tree of levels, or adds it below its parent's node (added the same way when missing), with
// room for as many children as the table says.
#include "D2Assert.h"
#include <new>
#include <xmmintrin.h>
#include <string.h>
struct Node_140C299A0
{
    bool bSkip;                             // 0x00
    int nId;                                // 0x04
    Node_140C299A0* pChildren;              // 0x08
    unsigned long long nChildren;           // 0x10
    void* pUnknown18;                       // 0x18
};
// Searches the node and its subtree for the id: returns the node itself when it has the id, otherwise the direct child
// whose subtree holds it; skipped nodes never match. Defined here because the caller keeps values in the registers this
// function is known to leave alone.
__declspec(noinline)
// 0x0000000140C299A0
static Node_140C299A0* sub_0000000140C299A0(Node_140C299A0* pNode, int nId)
{
    if (pNode->bSkip)
        return 0;
    if (pNode->nId == nId)
        return pNode;
    Node_140C299A0* pEnd = pNode->pChildren + pNode->nChildren;
    for (Node_140C299A0* pChild = pNode->pChildren; pChild != pEnd; ++pChild)
    {
        if (sub_0000000140C299A0(pChild, nId))
            return pChild;
    }
    return 0;
}

// Its body, inlined at the top level.
static __forceinline Node_140C299A0* FindNode(Node_140C299A0* pNode, int nId)
{
    if (pNode->bSkip)
        return 0;
    if (pNode->nId == nId)
        return pNode;
    Node_140C299A0* pEnd = pNode->pChildren + pNode->nChildren;
    for (Node_140C299A0* pChild = pNode->pChildren; pChild != pEnd; ++pChild)
    {
        if (sub_0000000140C299A0(pChild, nId))
            return pChild;
    }
    return 0;
}

struct Vector_140C2AB80
{
    Node_140C299A0* pData;                  // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline Vector_140C2AB80() : nSize(0)
    {
        *(&nSize + 1) = 0;
    }
    void Reserve(unsigned long long nRequired);   // 0x0000000140C2AB80
};
struct NewNode_140C29DC0
{
    unsigned char nKind = 0xFF;             // 0x00
    int nId;                                // 0x04
    Vector_140C2AB80 tChildren;             // 0x08
};
struct Group_140C29DC0
{
    int n00;                                // 0x00
    int nParent;                            // 0x04
    char unk0x08[0x0C];
    unsigned int nChildren;                 // 0x14
};
struct D2DataTablesStrc
{
    char unk0x0000[0x14A0];
    Group_140C29DC0* pLevelGroups;          // 0x14A0
    int nLevelGroups;                       // 0x14A8
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40

// Without the version check: it has been made by then.
static __forceinline bool IsGroup(unsigned char nVersion, int nId)
{
    return nId > 0 && nId < g_aDataTables[nVersion].pDataTables->nLevelGroups;
}
static __forceinline Group_140C29DC0* GetGroup(unsigned char nVersion, int nId)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    if (!IsGroup(nVersion, nId))
        return nullptr;
    return &g_aDataTables[nVersion].pDataTables->pLevelGroups[nId];
}

struct Tree_140C29DC0
{
    NewNode_140C29DC0* Add(unsigned char nVersion, Vector_140C2AB80* pNodes, int nId);
};

// 0x0000000140C29DC0
NewNode_140C29DC0* Tree_140C29DC0::Add(unsigned char nVersion, Vector_140C2AB80* pNodes, int nId)
{
    unsigned long long nSize = pNodes->nSize;
    Node_140C299A0* pEnd = pNodes->pData + nSize;
    for (Node_140C299A0* p = pNodes->pData; p != pEnd; ++p)
    {
        Node_140C299A0* pFound = FindNode(p, nId);
        if (pFound)
            return (NewNode_140C29DC0*)pFound;
    }
    Group_140C29DC0* pGroup = GetGroup(nVersion, nId);
    if (IsGroup(nVersion, pGroup->nParent))
    {
        pNodes = &Add(nVersion, pNodes, pGroup->nParent)->tChildren;
        nSize = pNodes->nSize;
    }
    if (nSize == pNodes->nCapacity)
    {
        pNodes->Reserve(pNodes->nCapacity + 1);
        nSize = pNodes->nSize;
    }
    NewNode_140C29DC0* pNew = (NewNode_140C29DC0*)(pNodes->pData + nSize);
    _mm_storeu_ps((float*)pNew, _mm_setzero_ps());
    _mm_storeu_ps((float*)pNew + 4, _mm_setzero_ps());
    new (pNew) NewNode_140C29DC0;
    ++pNodes->nSize;
    pNew->nKind = 0;
    pNew->nId = nId;
    pNew->tChildren.Reserve(pGroup->nChildren);
    return pNew;
}
