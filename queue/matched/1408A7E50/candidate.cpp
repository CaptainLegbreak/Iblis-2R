// Sets the object's resource, picks its key, then rebuilds the second node list from the 0xFD entry. Sibling of 0x1408A8050.
// (shared helpers:) Switches the object's list of pool nodes to the entry of the inner table for the current key (or the next one when
// asked and present); frees the old nodes and makes one node per item of the new entry. Returns whether it changed.
#include <intrin.h>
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

struct Resource_14089C0D0
{
    char unk0x000[0xC4];
    long nUses;                             // 0xC4
    char unk0x0C8[0x1D0 - 0xC8];
    Map_1408A8050 tMap;                     // 0x1D0, searched by 0x1405D52B0
    char unk0x1E0[0x1F1 - 0x1E0];
    unsigned char nKey;                     // 0x1F1

    void Release();   // 0x000000014089C0D0
};

struct Object_1408A7E50
{
    char unk0x000[0x08];
    void* p08;                              // 0x08
    char unk0x010[0x20 - 0x10];
    Resource_14089C0D0* pResource;          // 0x20
    char unk0x028[0x38 - 0x28];
    unsigned char nKey;                     // 0x38
    char unk0x039[0x5D0 - 0x39];
    NodeArray_1408A8050 tNodes;             // 0x5D0
};

struct Ref_1408A7E50
{
    Resource_14089C0D0* p;
};

struct Object_1408A8050;
bool sub_00000001408A8050(Object_1408A8050* pThis, bool bNext);   // 0x00000001408A8050
// iblis: differs the same object, seen through the types this unit names
struct Self_90CAC0;
bool* sub_000000014089B4A0(Self_90CAC0* pSelf);   // 0x000000014089B4A0
// iblis: differs the same function, seen through the types this unit names
struct Filter_1408A8A20;
void sub_00000001408A8A20(Filter_1408A8A20* pFilter);   // 0x00000001408A8A20

inline Entry_1405D52B0* Find(Map_1408A8050* pMap, int nKey)
{
    return sub_00000001405D52B0(reinterpret_cast<const Table_1405D52B0*>(pMap), &nKey);
}

inline Node_1408A8050* NewNode(void* pItem)
{
    AcquireSRWLockExclusive(&g_0000000141D5FCB8);
    Node_1408A8050* pNode = static_cast<Node_1408A8050*>(sub_0000000140B4DC60(&g_0000000141D5FC20));
    ReleaseSRWLockExclusive(&g_0000000141D5FCB8);
    pNode->pItem = pItem;
    pNode->pUnused08 = nullptr;
    pNode->pUnused10 = nullptr;
    return pNode;
}

// 0x00000001408A7E50
void sub_00000001408A7E50(Object_1408A7E50* pThis, const Ref_1408A7E50& tResource, bool bNext)
{
    Resource_14089C0D0* pResource = tResource.p;
    if (pResource != pThis->pResource)
    {
        if (pThis->pResource)
            pThis->pResource->Release();
        pThis->pResource = pResource;
        if (pResource)
            _InterlockedExchangeAdd(&pResource->nUses, 1);
    }
    pThis->nKey = pThis->pResource->nKey;
    sub_00000001408A8050(reinterpret_cast<Object_1408A8050*>(pThis), bNext);

    for (Node_1408A8050* pNode : pThis->tNodes)
    {
        pNode->pItem = nullptr;
        AcquireSRWLockExclusive(&g_0000000141D5FCB8);
        sub_0000000140B4DDE0(&g_0000000141D5FC20, pNode);
        ReleaseSRWLockExclusive(&g_0000000141D5FCB8);
    }
    pThis->tNodes.nCount = 0;
    sub_00000001408A9230(reinterpret_cast<PtrVector_1408A9230*>(&pThis->tNodes), Find(&pThis->pResource->tMap, 0xFD)->nItems);

    for (void* pItem : *Find(&pThis->pResource->tMap, 0xFD))
        pThis->tNodes.Append(NewNode(pItem));

    if (*sub_000000014089B4A0(reinterpret_cast<Self_90CAC0*>(tResource.p)))
        pThis->p08 = nullptr;
    sub_00000001408A8A20(reinterpret_cast<Filter_1408A8A20*>(pThis));
}
