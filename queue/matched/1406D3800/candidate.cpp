// iblis: std:c++17
// starts FreeType with the game's memory functions, loads the fonts and makes one reference per loaded resource
#include "D2R/Allocator.h"

struct IMemory_1406D3800
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IMemory_1406D3800* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the same function, seen through the types this unit names

struct Allocator_1409D8E00
{
    void* pUser;                            // 0x00
    void* pAllocate;                        // 0x08
    void* pFree;                            // 0x10
    void* pReallocate;                      // 0x18
};
extern Allocator_1409D8E00 g_0000000141EF7148;   // 0x0000000141EF7148
// iblis: differs the same global, seen through the types this unit names
extern struct State_1409D8E00* g_0000000141EF7038;   // 0x0000000141EF7038
// iblis: differs the same global, seen through the types this unit names
void* sub_00000001406D09B0(void* unused, int n);   // 0x00000001406D09B0
void sub_00000001406D09D0();   // 0x00000001406D09D0
void sub_00000001406D09F0();   // 0x00000001406D09F0
// iblis: differs the same function, seen through the types this unit names
int sub_00000001409D8E00();   // 0x00000001409D8E00
int sub_00000001409D89E0(struct State_1409D8E00* library, const struct FT_Module_Class_* clazz);   // 0x00000001409D89E0
// iblis: differs the same function, seen through the types this unit names
extern const struct FT_Module_Class_* const g_000000014165DE90[];   // 0x000000014165DE90
void sub_00000001406D0B20(int nFont, const char* szPath);   // 0x00000001406D0B20
extern const char* const g_00000001416597D0[11];   // 0x00000001416597D0

struct Ref_140663DD0
{
    void* pResource = nullptr;              // 0x00
    void* pOwner = nullptr;                 // 0x08

    __forceinline Ref_140663DD0(void* pFrom);
    __forceinline ~Ref_140663DD0();
};
void sub_0000000140663BF0(void* pBuffer, void* pSource, void* pExtra);   // 0x0000000140663BF0
void sub_0000000140663DD0(Ref_140663DD0* pThis);   // 0x0000000140663DD0
void sub_00000001406D60B0(void** ppFirst, void** ppLast);   // 0x00000001406D60B0
__forceinline Ref_140663DD0::Ref_140663DD0(void* pFrom) { sub_0000000140663BF0(this, pFrom, nullptr); }
__forceinline Ref_140663DD0::~Ref_140663DD0() { sub_0000000140663DD0(this); }

static __forceinline Ref_140663DD0* Make(void* const& pFrom)
{
    void* const pRaw = GetAllocator()->Allocate(sizeof(Ref_140663DD0), 16);
    if (!pRaw)
        return nullptr;
    return new (pRaw) Ref_140663DD0(pFrom);
}

struct Item_1406D3800
{
    Ref_140663DD0* p;                       // 0x00

    __forceinline explicit Item_1406D3800(Ref_140663DD0* q) : p(q) {}
    __forceinline Item_1406D3800(Item_1406D3800&& t) : p(t.Release()) {}
    __forceinline Ref_140663DD0* Release() { Ref_140663DD0* const q = p; p = nullptr; return q; }
    __forceinline ~Item_1406D3800()
    {
        if (p)
        {
            p->~Ref_140663DD0();
            GetAllocator()->Free(p);
        }
    }
};
struct Vector_1406D3800
{
    Item_1406D3800* pData;                          // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline void MoveRange(Item_1406D3800* p, Item_1406D3800* pEnd, Item_1406D3800* pTo)
    {
        for (; p != pEnd; ++p, ++pTo)
            new (pTo) Item_1406D3800(static_cast<Item_1406D3800&&>(*p));
    }
    __forceinline void Clear()
    {
        sub_00000001406D60B0(reinterpret_cast<void**>(pData), reinterpret_cast<void**>(pData + nSize));
        nSize = 0;
    }
    __forceinline void Reserve(unsigned long long nWanted)
    {
        if (nWanted > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nWanted)
                nNew = nWanted;
            nCapacity = nNew;
            Item_1406D3800* const pNew = static_cast<Item_1406D3800*>(sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Item_1406D3800), 16));
            MoveRange(pData, pData + nSize, pNew);
            sub_00000001406D60B0(reinterpret_cast<void**>(pData), reinterpret_cast<void**>(pData + nSize));
            if (!bNotOwned)
            {
                void* const pMemory = pData;
                sub_0000000140BB4BD0()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    __forceinline void PushBack(Item_1406D3800&& t)
    {
        const unsigned long long nIndex = &t - pData;
        if (nSize == nCapacity)
            Reserve(nCapacity + 1);
        Item_1406D3800* const pTo = pData + nSize;
        new (pTo) Item_1406D3800(nIndex < nSize ? pData[nIndex].Release() : t.Release());
        ++nSize;
    }
};
static Vector_1406D3800 g_0000000141A89200;   // 0x0000000141A89200
// iblis: differs the same global, seen through the types this unit names

struct Node_1406D3800
{
    Node_1406D3800* pNext;                          // 0x00
    void* pKey;                             // 0x08
    void* pValue;                           // 0x10
};
struct Iterator_1406D3800
{
    Node_1406D3800* pNode;
    Node_1406D3800** pBucket;
    Node_1406D3800** pEnd;

    __forceinline Iterator_1406D3800(Node_1406D3800** p, Node_1406D3800** pLast)
    {
        pNode = *p;
        if (!pNode)
        {
            for (++p; p < pLast; ++p)
            {
                pNode = *p;
                if (pNode)
                    break;
            }
        }
        pBucket = p;
        pEnd = pLast;
    }
    __forceinline void Skip()
    {
        for (++pBucket; pBucket < pEnd; ++pBucket)
        {
            pNode = *pBucket;
            if (pNode)
                break;
        }
    }
    __forceinline Iterator_1406D3800& operator++()
    {
        if (pNode)
            pNode = pNode->pNext;
        if (!pNode)
            Skip();
        return *this;
    }
};
struct Map_1406D3800
{
    unsigned long long nBuckets;            // 0x00
    Node_1406D3800** pBuckets;                      // 0x08
};
extern char g_0000000141A89110[];   // 0x0000000141A89110
// iblis: differs the same global, seen through the types this unit names

// 0x00000001406D3800
void sub_00000001406D3800()
{
    g_0000000141EF7148.pUser = nullptr;
    g_0000000141EF7148.pAllocate = sub_00000001406D09B0;
    g_0000000141EF7148.pFree = sub_00000001406D09D0;
    g_0000000141EF7148.pReallocate = sub_00000001406D09F0;
    sub_00000001409D8E00();
    struct State_1409D8E00* const pLibrary = g_0000000141EF7038;
    for (const struct FT_Module_Class_* const* p = g_000000014165DE90; *p; ++p)
        sub_00000001409D89E0(pLibrary, *p);
    for (int n = 0; n < 11; ++n)
        sub_00000001406D0B20(n, g_00000001416597D0[n]);
    g_0000000141A89200.Clear();
    if ((*(Map_1406D3800*)g_0000000141A89110).pBuckets)
    {
        for (Iterator_1406D3800 it((*(Map_1406D3800*)g_0000000141A89110).pBuckets, (*(Map_1406D3800*)g_0000000141A89110).pBuckets + (*(Map_1406D3800*)g_0000000141A89110).nBuckets); it.pNode; ++it)
            g_0000000141A89200.PushBack(Item_1406D3800(Make(it.pNode->pValue)));
    }
}
