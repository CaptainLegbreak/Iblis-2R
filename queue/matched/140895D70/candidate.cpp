// iblis: std:c++17
// sets the number of elements: drops the ones past it, or adds empty ones
#include <new>
template<class T> __forceinline T Hold1(T v) { T r = v; T& q = r; return q; }
template<class T> __forceinline T Hold2(const T& v) { T r = v; const T& q = r; return q; }
template<class T> struct HoldS { T v; };
template<class T> __forceinline T Hold3(T v) { HoldS<T> s; s.v = v; const HoldS<T>& r = s; return r.v; }
template<class T> __forceinline bool Hold4(T v) { bool b = !!v; bool& q = b; return q; }
template<class T> __forceinline int Hold5(T v) { int n = (int)v; int& q = n; return q; }
struct IMemory_140895D70
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern void** g_0000000141C1DCD0;   // 0x0000000141C1DCD0

struct List_140895D70
{
    void* pItems;                           // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nRoom;               // 0x10, top bit: the room inside
    void* aRoom[16];                        // 0x18

    void sub_0000000140552670(List_140895D70* pOther);   // 0x0000000140552670
    __forceinline List_140895D70()
    {
        nCount = 0;
        pItems = aRoom;
        nRoom = 0x8000000000000008;
    }
    __forceinline List_140895D70(List_140895D70&& t) : List_140895D70() { sub_0000000140552670(&t); }
};
struct Item_140895D70
{
    List_140895D70 tList;                           // 0x00
};
void sub_0000000140548770(Item_140895D70* pFirst, Item_140895D70* pLast);   // 0x0000000140548770
// iblis: differs the same function, seen through the types this unit names

struct Vector_140895D70
{
    Item_140895D70* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline void* Allocate(unsigned long long nBytes, unsigned long long nAlignment)
    {
        return !nBytes ? nullptr : reinterpret_cast<IMemory_140895D70*>((IMemory_140895D70**)&g_0000000141C1DCD0)->Allocate(nBytes, nAlignment);
    }
    static __forceinline void MoveRange(Item_140895D70* p, Item_140895D70* pEnd, Item_140895D70* pTo)
    {
        for (; p != pEnd; ++pTo, ++p)
            new (pTo) Item_140895D70(static_cast<Item_140895D70&&>(*p));
    }
    __forceinline void Reserve(unsigned long long nWanted)
    {
        if (nWanted > nCapacity)
        {
            unsigned long long nNew = nCapacity + (nCapacity >> 1);
            if (nNew < nWanted)
                nNew = nWanted;
            nCapacity = nNew;
            Item_140895D70* const pNew = static_cast<Item_140895D70*>(Allocate(nNew * sizeof(Item_140895D70), 8));
            MoveRange(pData, pData + nSize, pNew);
            sub_0000000140548770(pData, pData + nSize);
            if (!bNotOwned && pData)
            {
                void* const pMemory = pData;
                reinterpret_cast<IMemory_140895D70*>((IMemory_140895D70**)&g_0000000141C1DCD0)->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    __forceinline void Erase(Item_140895D70* pFirst, Item_140895D70* pLast)
    {
        if (Hold5(pFirst != pLast))
        {
            sub_0000000140548770(pFirst, pLast);
            nSize = pFirst - pData;
        }
    }
    void Resize(unsigned long long nCount);
};

// 0x0000000140895D70
void Vector_140895D70::Resize(unsigned long long nCount)
{
    if (nCount < nSize)
    {
        Erase(pData + nCount, pData + nSize);
    }
    else if (nCount > nSize)
    {
        Reserve(nCount);
        Item_140895D70* const pEnd = pData + nCount;
        for (Item_140895D70* p = pData + nSize; p != pEnd; ++p)
            new (p) Item_140895D70();
        nSize = nCount;
    }
}
