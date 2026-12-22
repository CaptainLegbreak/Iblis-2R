// iblis: std:c++17
// adds a key and its list unless the key is there; says where it is and whether it is new
#include <new>
template<class T> struct AtS { T* b; __forceinline T& operator[](unsigned long long i) const { return b[i]; } };
template<class T, class I> __forceinline T& AtK(T* p, I i) { AtS<I> s; I n = i; s.b = &n; return p[*s.b]; }
struct IMemory_1408F7F30
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IMemory_1408F7F30* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the same function, seen through the types this unit names

struct Part_1408F7F30
{
    void* a[2];                             // 0x00
};
void sub_0000000140548190(Part_1408F7F30* pFirst, Part_1408F7F30* pLast);   // 0x0000000140548190
// iblis: differs the same function, seen through the types this unit names
struct List_1408F7F30
{
    Part_1408F7F30* pData;                  // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bBorrowed : 1;
    Part_1408F7F30 aRoom[4];                // 0x18

    void sub_000000014057ED20(const List_1408F7F30& t);   // 0x000000014057ED20
    void sub_000000014057F740(List_1408F7F30&& t);   // 0x000000014057F740
    __forceinline List_1408F7F30(const List_1408F7F30& t) : nCapacity(0), bBorrowed(0) { nSize = 0; pData = aRoom; nCapacity = 4; bBorrowed = 1; sub_000000014057ED20(t); }
    __forceinline ~List_1408F7F30()
    {
        sub_0000000140548190(pData, pData + nSize);
        if (!bBorrowed)
        {
            void* const pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};
struct Item_1408F7F30
{
    unsigned int nKey;                      // 0x00
    List_1408F7F30 tList;                   // 0x08

    __forceinline Item_1408F7F30(const unsigned int& n, const List_1408F7F30& t) : nKey(n), tList(t) {}
    __forceinline Item_1408F7F30(const Item_1408F7F30& t) : nKey(t.nKey), tList(t.tList) {}
    __forceinline Item_1408F7F30& operator=(Item_1408F7F30&& t) { nKey = t.nKey; tList.sub_000000014057F740(static_cast<List_1408F7F30&&>(t.tList)); return *this; }
};
void sub_00000001408F85B0(Item_1408F7F30* pFirst, Item_1408F7F30* pLast, Item_1408F7F30* pTo);   // 0x00000001408F85B0
// iblis: differs the same function, seen through the types this unit names
void sub_00000001408F8320(Item_1408F7F30* pFirst, Item_1408F7F30* pLast);   // 0x00000001408F8320
// iblis: differs the same function, seen through the types this unit names

// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_1408F7F30
{
    Item_1408F7F30* pFirst;                 // 0x00
    Item_1408F7F30* pAssign;                // 0x08
    Item_1408F7F30* pLast;                  // 0x10
};
struct Found_1408F7F30
{
    Item_1408F7F30* p;                      // 0x00
    bool bNew;                              // 0x08

    __forceinline Found_1408F7F30(Item_1408F7F30* pAt, bool b) : p(pAt), bNew(b) {}
};
struct Vector_1408F83A0
{
    Item_1408F7F30* pData;                  // 0x00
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
            Item_1408F7F30* const pNew = static_cast<Item_1408F7F30*>(sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Item_1408F7F30), 16));
            sub_00000001408F85B0(pData, pData + nSize, pNew);
            sub_00000001408F8320(pData, pData + nSize);
            if (!bNotOwned)
            {
                void* const pMemory = pData;
                sub_0000000140BB4BD0()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    __forceinline Item_1408F7F30* LowerBound(const unsigned int& nKey)
    {
        Item_1408F7F30* pLower = pData;
        Item_1408F7F30* pLast = pData + nSize;
        while (pLower != pLast)
        {
            Item_1408F7F30* const pMiddle = pLower + (pLast - pLower) / 2;
            if (pMiddle->nKey < nKey)
                pLower = pMiddle + 1;
            else
                pLast = pMiddle;
        }
        return pLower;
    }
    Gap_1408F7F30 InsertGap(Item_1408F7F30* pWhere);   // 0x00000001408F83A0
    // iblis: differs the same function, seen through the types this unit names
    Found_1408F7F30 Insert(const unsigned int& nKey, const List_1408F7F30& tList);
};

// 0x00000001408F7F30
Found_1408F7F30 Vector_1408F83A0::Insert(const unsigned int& nKey, const List_1408F7F30& tList)
{
    Item_1408F7F30* const pBegin = pData;
    Item_1408F7F30* const pEnd = pData + nSize;
    Item_1408F7F30 tNew(nKey, tList);
    Item_1408F7F30* const p = LowerBound(tNew.nKey);
    const long long nAt = p - pBegin;
    Item_1408F7F30* pNew;
    if (p == pEnd)
    {
        if (nSize == nCapacity)
            Reserve(nCapacity + 1);
        new ((&AtK(pData, nSize))) Item_1408F7F30(tNew);
        ++nSize;
        pNew = pData + nAt;
    }
    else
    {
        if (tNew.nKey >= p->nKey)
            return Found_1408F7F30(p, false);
        const long long nHere = p - pData;
        const Gap_1408F7F30 tGap = InsertGap(p);
        Item_1408F7F30* const pLive = tGap.pFirst;
        Item_1408F7F30* const pRaw = tGap.pAssign;
        if (pLive == pRaw)
            new (pRaw) Item_1408F7F30(tNew);
        else
            *pLive = Item_1408F7F30(tNew);
        pNew = pData + nHere;
    }
    return Found_1408F7F30(pNew, true);
}
