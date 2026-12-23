// iblis: std:c++17
// sets the number of elements: drops the ones past it, or adds empty ones
#include <new>
template<class T> __forceinline T Hold1(T v) { T r = v; T& q = r; return q; }
template<class T> __forceinline T Hold2(const T& v) { T r = v; const T& q = r; return q; }
template<class T> struct HoldS { T v; };
template<class T> __forceinline T Hold3(T v) { HoldS<T> s; s.v = v; const HoldS<T>& r = s; return r.v; }
template<class T> __forceinline bool Hold4(T v) { bool b = !!v; bool& q = b; return q; }
template<class T> __forceinline int Hold5(T v) { int n = (int)v; int& q = n; return q; }
struct IMemory_140907390
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern void** g_0000000141D0CEA0;   // 0x0000000141D0CEA0
// iblis: differs the same global, seen through the types this unit names

struct List_140907390
{
    void* pItems;                           // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nRoom;               // 0x10, top bit: the room inside
    void* aRoom[16];                        // 0x18

    void sub_00000001405C10E0(List_140907390* pOther);   // 0x00000001405C10E0
    __forceinline List_140907390()
    {
        nCount = 0;
        pItems = aRoom;
        nRoom = 0x8000000000000008;
    }
    __forceinline List_140907390(List_140907390&& t) : List_140907390() { sub_00000001405C10E0(&t); }
};
struct Item_140907390
{
    List_140907390 tList;                           // 0x00
};
void sub_00000001405B7240(Item_140907390* pFirst, Item_140907390* pLast);   // 0x00000001405B7240
// iblis: differs the same function, seen through the types this unit names

struct Vector_140907390
{
    Item_140907390* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline void* Allocate(unsigned long long nBytes, unsigned long long nAlignment)
    {
        return !nBytes ? nullptr : reinterpret_cast<IMemory_140907390*>((IMemory_140907390**)&g_0000000141D0CEA0)->Allocate(nBytes, nAlignment);
    }
    static __forceinline void MoveRange(Item_140907390* p, Item_140907390* pEnd, Item_140907390* pTo)
    {
        for (; p != pEnd; ++pTo, ++p)
            new (pTo) Item_140907390(static_cast<Item_140907390&&>(*p));
    }
    __forceinline void Reserve(unsigned long long nWanted)
    {
        if (nWanted > nCapacity)
        {
            unsigned long long nNew = nCapacity + (nCapacity >> 1);
            if (nNew < nWanted)
                nNew = nWanted;
            nCapacity = nNew;
            Item_140907390* const pNew = static_cast<Item_140907390*>(Allocate(nNew * sizeof(Item_140907390), 8));
            MoveRange(pData, pData + nSize, pNew);
            sub_00000001405B7240(pData, pData + nSize);
            if (!bNotOwned && pData)
            {
                void* const pMemory = pData;
                reinterpret_cast<IMemory_140907390*>((IMemory_140907390**)&g_0000000141D0CEA0)->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    __forceinline void Erase(Item_140907390* pFirst, Item_140907390* pLast)
    {
        if (Hold5(pFirst != pLast))
        {
            sub_00000001405B7240(pFirst, pLast);
            nSize = pFirst - pData;
        }
    }
    void Resize(unsigned long long nCount);
};

// 0x0000000140907390
void Vector_140907390::Resize(unsigned long long nCount)
{
    if (nCount < nSize)
    {
        Erase(pData + nCount, pData + nSize);
    }
    else if (nCount > nSize)
    {
        Reserve(nCount);
        Item_140907390* const pEnd = pData + nCount;
        for (Item_140907390* p = pData + nSize; p != pEnd; ++p)
            new (p) Item_140907390();
        nSize = nCount;
    }
}
