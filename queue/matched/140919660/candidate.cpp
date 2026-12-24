// Switches the object's list of pool nodes to the entry of the inner table for the current key (or the next one when
// asked and present); frees the old nodes and makes one node per item of the new entry. Returns whether it changed.
#include "D2Assert.h"

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct sub_0000000140BC7BB0_Object;
void* sub_0000000140BC8000(sub_0000000140BC7BB0_Object* pPool);   // 0x0000000140BC8000
void sub_0000000140BC8180(sub_0000000140BC7BB0_Object* pPool, void* pItem);   // 0x0000000140BC8180
// iblis: differs the same function, seen through the types this unit names

extern _RTL_SRWLOCK g_0000000141E4EF68;   // 0x0000000141E4EF68
extern sub_0000000140BC7BB0_Object g_0000000141E4EED0;   // 0x0000000141E4EED0

struct Entry_140644C20
{
    int nKey;                               // 0x00
    char unk0x04[4];
    void** ppItems;                         // 0x08
    unsigned long long nItems;              // 0x10
    char unk0x18[0x40 - 0x18];

    void** begin() const { return ppItems; }
    void** end() const { return ppItems + nItems; }
};

struct Table_140644C20;
Entry_140644C20* sub_0000000140644C20(const Table_140644C20* pTable, const int* pKey);   // 0x0000000140644C20

struct Map_140919660
{
    Entry_140644C20* pEntries;              // 0x00
    unsigned long long nEntries;            // 0x08
};

struct Node_140919660
{
    void* pItem;                            // 0x00
    void* pUnused08;                        // 0x08
    void* pUnused10;                        // 0x10
};

struct PtrVector_14091A840;
void sub_000000014091A840(PtrVector_14091A840* pVector, unsigned long long nWanted);   // 0x000000014091A840

struct NodeArray_140919660
{
    Node_140919660** pData;                 // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    Node_140919660** begin() const { return pData; }
    Node_140919660** end() const { return pData + nCount; }

    void Append(Node_140919660* const& pNode)
    {
        const unsigned long long nIndex = &pNode - pData;
        if (nCount == nCapacity)
            sub_000000014091A840(reinterpret_cast<PtrVector_14091A840*>(this), nCapacity + 1);
        Node_140919660** pSlot = &pData[nCount];
        Node_140919660* pValue = pNode;
        if (nIndex < nCount)
            pValue = pData[nIndex];
        *pSlot = pValue;
        ++nCount;
    }
};

struct Inner_140919660
{
    char unk0x000[0x1A8];
    unsigned char nKey;                     // 0x1A8
    char unk0x1A9[0x1D0 - 0x1A9];
    Map_140919660 tMap;                     // 0x1D0, searched by 0x140644C20
};

struct Object_140919660
{
    char unk0x000[0x20];
    Inner_140919660* pInner;                // 0x20
    char unk0x028[0x310 - 0x28];
    NodeArray_140919660 tNodes;             // 0x310
    char unk0x328[0x640 - 0x328];
    bool bNext;                             // 0x640
};

inline Entry_140644C20* Find(Map_140919660* pMap, int nKey)
{
    return sub_0000000140644C20(reinterpret_cast<const Table_140644C20*>(pMap), &nKey);
}

inline Entry_140644C20* End(Map_140919660* pMap)
{
    return pMap->pEntries + pMap->nEntries;
}

inline Node_140919660* NewNode()
{
    AcquireSRWLockExclusive(&g_0000000141E4EF68);
    Node_140919660* pNode = static_cast<Node_140919660*>(sub_0000000140BC8000(&g_0000000141E4EED0));
    ReleaseSRWLockExclusive(&g_0000000141E4EF68);
    pNode->pItem = nullptr;
    pNode->pUnused08 = nullptr;
    pNode->pUnused10 = nullptr;
    return pNode;
}

// 0x0000000140919660
bool sub_0000000140919660(Object_140919660* pThis, bool bNext)
{
    Inner_140919660* pInner = pThis->pInner;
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

    Entry_140644C20* pEntry = Find(&pInner->tMap, nKey);
    void* pFirst = pEntry->nItems > 0 ? pEntry->ppItems[0] : nullptr;
    void* pCurrent = pThis->tNodes.nCount > 0 ? pThis->tNodes.pData[0]->pItem : nullptr;
    const bool bChanged = pFirst != pCurrent;
    if (bChanged)
    {
        for (Node_140919660* pNode : pThis->tNodes)
        {
            pNode->pItem = nullptr;
            AcquireSRWLockExclusive(&g_0000000141E4EF68);
            sub_0000000140BC8180(&g_0000000141E4EED0, pNode);
            ReleaseSRWLockExclusive(&g_0000000141E4EF68);
        }
        pThis->tNodes.nCount = 0;
        sub_000000014091A840(reinterpret_cast<PtrVector_14091A840*>(&pThis->tNodes), pEntry->nItems);

        for (void*& rItem : *pEntry)
        {
            Node_140919660* pNode = NewNode();
            pNode->pItem = rItem;
            pThis->tNodes.Append(pNode);
        }
    }
    return bChanged;
}

