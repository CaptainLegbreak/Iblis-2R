// Sets the object's resource, picks its key, then rebuilds the second node list from the 0xFD entry. Sibling of 0x140919660.
// (shared helpers:) Switches the object's list of pool nodes to the entry of the inner table for the current key (or the next one when
// asked and present); frees the old nodes and makes one node per item of the new entry. Returns whether it changed.
#include <intrin.h>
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

struct Resource_14090D6F0
{
    char unk0x000[0xC4];
    long nUses;                             // 0xC4
    char unk0x0C8[0x1D0 - 0xC8];
    Map_140919660 tMap;                     // 0x1D0, searched by 0x140644C20
    char unk0x1E0[0x1F1 - 0x1E0];
    unsigned char nKey;                     // 0x1F1

    void Release();   // 0x000000014090D6F0
};

struct Object_140919460
{
    char unk0x000[0x08];
    void* p08;                              // 0x08
    char unk0x010[0x20 - 0x10];
    Resource_14090D6F0* pResource;          // 0x20
    char unk0x028[0x38 - 0x28];
    unsigned char nKey;                     // 0x38
    char unk0x039[0x5D0 - 0x39];
    NodeArray_140919660 tNodes;             // 0x5D0
};

struct Ref_140919460
{
    Resource_14090D6F0* p;
};

struct Object_140919660;
bool sub_0000000140919660(Object_140919660* pThis, bool bNext);   // 0x0000000140919660
// iblis: differs the same object, seen through the types this unit names
struct Self_90CAC0;
bool* sub_000000014090CAC0(Self_90CAC0* pSelf);   // 0x000000014090CAC0
// iblis: differs the same function, seen through the types this unit names
struct Filter_14091A030;
void sub_000000014091A030(Filter_14091A030* pFilter);   // 0x000000014091A030

inline Entry_140644C20* Find(Map_140919660* pMap, int nKey)
{
    return sub_0000000140644C20(reinterpret_cast<const Table_140644C20*>(pMap), &nKey);
}

inline Node_140919660* NewNode(void* pItem)
{
    AcquireSRWLockExclusive(&g_0000000141E4EF68);
    Node_140919660* pNode = static_cast<Node_140919660*>(sub_0000000140BC8000(&g_0000000141E4EED0));
    ReleaseSRWLockExclusive(&g_0000000141E4EF68);
    pNode->pItem = pItem;
    pNode->pUnused08 = nullptr;
    pNode->pUnused10 = nullptr;
    return pNode;
}

// 0x0000000140919460
void sub_0000000140919460(Object_140919460* pThis, const Ref_140919460& tResource, bool bNext)
{
    Resource_14090D6F0* pResource = tResource.p;
    if (pResource != pThis->pResource)
    {
        if (pThis->pResource)
            pThis->pResource->Release();
        pThis->pResource = pResource;
        if (pResource)
            _InterlockedExchangeAdd(&pResource->nUses, 1);
    }
    pThis->nKey = pThis->pResource->nKey;
    sub_0000000140919660(reinterpret_cast<Object_140919660*>(pThis), bNext);

    for (Node_140919660* pNode : pThis->tNodes)
    {
        pNode->pItem = nullptr;
        AcquireSRWLockExclusive(&g_0000000141E4EF68);
        sub_0000000140BC8180(&g_0000000141E4EED0, pNode);
        ReleaseSRWLockExclusive(&g_0000000141E4EF68);
    }
    pThis->tNodes.nCount = 0;
    sub_000000014091A840(reinterpret_cast<PtrVector_14091A840*>(&pThis->tNodes), Find(&pThis->pResource->tMap, 0xFD)->nItems);

    for (void* pItem : *Find(&pThis->pResource->tMap, 0xFD))
        pThis->tNodes.Append(NewNode(pItem));

    if (*sub_000000014090CAC0(reinterpret_cast<Self_90CAC0*>(tResource.p)))
        pThis->p08 = nullptr;
    sub_000000014091A030(reinterpret_cast<Filter_14091A030*>(pThis));
}
