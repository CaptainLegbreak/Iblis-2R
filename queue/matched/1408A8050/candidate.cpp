// Switches the object's list of pool nodes to the entry of the inner table for the current key (or the next one when
// asked and present); frees the old nodes and makes one node per item of the new entry. Returns whether it changed.
#include "D2Assert.h"

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct sub_0000000140B4D810_Object;
void* sub_0000000140B4DC60(sub_0000000140B4D810_Object* pPool);   // 0x0000000140B4DC60
void sub_0000000140B4DDE0(sub_0000000140B4D810_Object* pPool, void* pItem);   // 0x0000000140B4DDE0
// iblis: differs the same function, seen through the types this unit names

extern _RTL_SRWLOCK g_0000000141D5FCB8;   // 0x0000000141D5FCB8
extern sub_0000000140B4D810_Object g_0000000141D5FC20;   // 0x0000000141D5FC20

struct Entry_1405D52B0
{
    int nKey;                               // 0x00
    char unk0x04[4];
    void** ppItems;                         // 0x08
    unsigned long long nItems;              // 0x10
    char unk0x18[0x40 - 0x18];

    void** begin() const { return ppItems; }
    void** end() const { return ppItems + nItems; }
};

struct Table_1405D52B0;
Entry_1405D52B0* sub_00000001405D52B0(const Table_1405D52B0* pTable, const int* pKey);   // 0x00000001405D52B0

struct Map_1408A8050
{
    Entry_1405D52B0* pEntries;              // 0x00
    unsigned long long nEntries;            // 0x08
};

struct Node_1408A8050
{
    void* pItem;                            // 0x00
    void* pUnused08;                        // 0x08
    void* pUnused10;                        // 0x10
};

struct PtrVector_1408A9230;
void sub_00000001408A9230(PtrVector_1408A9230* pVector, unsigned long long nWanted);   // 0x00000001408A9230

struct NodeArray_1408A8050
{
    Node_1408A8050** pData;                 // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    Node_1408A8050** begin() const { return pData; }
    Node_1408A8050** end() const { return pData + nCount; }

    void Append(Node_1408A8050* const& pNode)
    {
        const unsigned long long nIndex = &pNode - pData;
        if (nCount == nCapacity)
            sub_00000001408A9230(reinterpret_cast<PtrVector_1408A9230*>(this), nCapacity + 1);
        Node_1408A8050** pSlot = &pData[nCount];
        Node_1408A8050* pValue = pNode;
        if (nIndex < nCount)
            pValue = pData[nIndex];
        *pSlot = pValue;
        ++nCount;
    }
};

struct Inner_1408A8050
{
    char unk0x000[0x1A8];
    unsigned char nKey;                     // 0x1A8
    char unk0x1A9[0x1D0 - 0x1A9];
    Map_1408A8050 tMap;                     // 0x1D0, searched by 0x1405D52B0
};

struct Object_1408A8050
{
    char unk0x000[0x20];
    Inner_1408A8050* pInner;                // 0x20
    char unk0x028[0x310 - 0x28];
    NodeArray_1408A8050 tNodes;             // 0x310
    char unk0x328[0x640 - 0x328];
    bool bNext;                             // 0x640
};

inline Entry_1405D52B0* Find(Map_1408A8050* pMap, int nKey)
{
    return sub_00000001405D52B0(reinterpret_cast<const Table_1405D52B0*>(pMap), &nKey);
}

inline Entry_1405D52B0* End(Map_1408A8050* pMap)
{
    return pMap->pEntries + pMap->nEntries;
}

inline Node_1408A8050* NewNode()
{
    AcquireSRWLockExclusive(&g_0000000141D5FCB8);
    Node_1408A8050* pNode = static_cast<Node_1408A8050*>(sub_0000000140B4DC60(&g_0000000141D5FC20));
    ReleaseSRWLockExclusive(&g_0000000141D5FCB8);
    pNode->pItem = nullptr;
    pNode->pUnused08 = nullptr;
    pNode->pUnused10 = nullptr;
    return pNode;
}

// 0x00000001408A8050
bool sub_00000001408A8050(Object_1408A8050* pThis, bool bNext)
{
    Inner_1408A8050* pInner = pThis->pInner;
    pThis->bNext = bNext;
    unsigned char nKey = pInner->nKey;
    if (bNext)
    {
        const int nNextKey = static_cast<unsigned char>(nKey + 1);
        if (Find(&pInner->tMap, nNextKey) != End(&pInner->tMap))
            nKey = static_cast<unsigned char>(nNextKey);
    }

    if (Find(&pInner->tMap, nKey) == End(&pInner->tMap))
        return false;

    Entry_1405D52B0* pEntry = Find(&pInner->tMap, nKey);
    void* pFirst = pEntry->nItems > 0 ? pEntry->ppItems[0] : nullptr;
    void* pCurrent = pThis->tNodes.nCount > 0 ? pThis->tNodes.pData[0]->pItem : nullptr;
    const bool bChanged = pFirst != pCurrent;
    if (bChanged)
    {
        for (Node_1408A8050* pNode : pThis->tNodes)
        {
            pNode->pItem = nullptr;
            AcquireSRWLockExclusive(&g_0000000141D5FCB8);
            sub_0000000140B4DDE0(&g_0000000141D5FC20, pNode);
            ReleaseSRWLockExclusive(&g_0000000141D5FCB8);
        }
        pThis->tNodes.nCount = 0;
        sub_00000001408A9230(reinterpret_cast<PtrVector_1408A9230*>(&pThis->tNodes), pEntry->nItems);

        for (void*& rItem : *pEntry)
        {
            Node_1408A8050* pNode = NewNode();
            pNode->pItem = rItem;
            pThis->tNodes.Append(pNode);
        }
    }
    return bChanged;
}

