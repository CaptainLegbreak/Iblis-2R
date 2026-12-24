// iblis: std:c++17
// adds a key and its list unless the key is there; says where it is and whether it is new
#include <new>
template<class T> struct AtS { T* b; __forceinline T& operator[](unsigned long long i) const { return b[i]; } };
template<class T, class I> __forceinline T& AtK(T* p, I i) { AtS<I> s; I n = i; s.b = &n; return p[*s.b]; }
struct IMemory_140886B40
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IMemory_140886B40* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the same function, seen through the types this unit names

struct Part_140886B40
{
    void* a[2];                             // 0x00
};
void sub_00000001404D9940(Part_140886B40* pFirst, Part_140886B40* pLast);   // 0x00000001404D9940
// iblis: differs the same function, seen through the types this unit names
struct List_140886B40
{
    Part_140886B40* pData;                  // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bBorrowed : 1;
    Part_140886B40 aRoom[4];                // 0x18

    void sub_0000000140510310(const List_140886B40& t);   // 0x0000000140510310
    void sub_0000000140510D30(List_140886B40&& t);   // 0x0000000140510D30
    __forceinline List_140886B40(const List_140886B40& t) : nCapacity(0), bBorrowed(0) { nSize = 0; pData = aRoom; nCapacity = 4; bBorrowed = 1; sub_0000000140510310(t); }
    __forceinline ~List_140886B40()
    {
        sub_00000001404D9940(pData, pData + nSize);
        if (!bBorrowed)
        {
            void* const pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};
struct Item_140886B40
{
    unsigned int nKey;                      // 0x00
    List_140886B40 tList;                   // 0x08

    __forceinline Item_140886B40(const unsigned int& n, const List_140886B40& t) : nKey(n), tList(t) {}
    __forceinline Item_140886B40(const Item_140886B40& t) : nKey(t.nKey), tList(t.tList) {}
    __forceinline Item_140886B40& operator=(Item_140886B40&& t) { nKey = t.nKey; tList.sub_0000000140510D30(static_cast<List_140886B40&&>(t.tList)); return *this; }
};
void sub_00000001408871C0(Item_140886B40* pFirst, Item_140886B40* pLast, Item_140886B40* pTo);   // 0x00000001408871C0
// iblis: differs the same function, seen through the types this unit names
void sub_0000000140886F30(Item_140886B40* pFirst, Item_140886B40* pLast);   // 0x0000000140886F30
// iblis: differs the same function, seen through the types this unit names

// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_140886B40
{
    Item_140886B40* pFirst;                 // 0x00
    Item_140886B40* pAssign;                // 0x08
    Item_140886B40* pLast;                  // 0x10
};
struct Found_140886B40
{
    Item_140886B40* p;                      // 0x00
    bool bNew;                              // 0x08

    __forceinline Found_140886B40(Item_140886B40* pAt, bool b) : p(pAt), bNew(b) {}
};
struct Vector_140886FB0
{
    Item_140886B40* pData;                  // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline void Reserve(unsigned long long nWanted)
    {
        if (nWanted > nCapacity)
        {
            const unsigned long long nWord = reinterpret_cast<const unsigned long long*>(this)[2];
            unsigned long long nNew = (nWord & 0x7FFFFFFFFFFFFFFF) + (nWord & 0x7FFFFFFFFFFFFFFF) / 2;
            if (nNew < nWanted)
                nNew = nWanted;
            nCapacity = nNew;
            Item_140886B40* const pNew = static_cast<Item_140886B40*>(sub_0000000140B3AC60()->Allocate(nNew * sizeof(Item_140886B40), 16));
            sub_00000001408871C0(pData, pData + nSize, pNew);
            sub_0000000140886F30(pData, pData + nSize);
            if (!bNotOwned)
            {
                void* const pMemory = pData;
                sub_0000000140B3AC60()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    __forceinline Item_140886B40* LowerBound(const unsigned int& nKey)
    {
        Item_140886B40* pLower = pData;
        Item_140886B40* pLast = pData + nSize;
        while (pLower != pLast)
        {
            Item_140886B40* const pMiddle = pLower + (pLast - pLower) / 2;
            if (pMiddle->nKey < nKey)
                pLower = pMiddle + 1;
            else
                pLast = pMiddle;
        }
        return pLower;
    }
    Gap_140886B40 InsertGap(Item_140886B40* pWhere);   // 0x0000000140886FB0
    // iblis: differs the same function, seen through the types this unit names
    Found_140886B40 Insert(const unsigned int& nKey, const List_140886B40& tList);
};

// 0x0000000140886B40
Found_140886B40 Vector_140886FB0::Insert(const unsigned int& nKey, const List_140886B40& tList)
{
    Item_140886B40* const pBegin = pData;
    Item_140886B40* const pEnd = pData + nSize;
    Item_140886B40 tNew(nKey, tList);
    Item_140886B40* const p = LowerBound(tNew.nKey);
    const long long nAt = p - pBegin;
    Item_140886B40* pNew;
    if (p == pEnd)
    {
        if (nSize == nCapacity)
            Reserve(nCapacity + 1);
        new ((&AtK(pData, nSize))) Item_140886B40(tNew);
        ++nSize;
        pNew = pData + nAt;
    }
    else
    {
        if (tNew.nKey >= p->nKey)
            return Found_140886B40(p, false);
        const long long nHere = p - pData;
        const Gap_140886B40 tGap = InsertGap(p);
        Item_140886B40* const pLive = tGap.pFirst;
        Item_140886B40* const pRaw = tGap.pAssign;
        if (pLive == pRaw)
            new (pRaw) Item_140886B40(tNew);
        else
            *pLive = Item_140886B40(tNew);
        pNew = pData + nHere;
    }
    return Found_140886B40(pNew, true);
}
