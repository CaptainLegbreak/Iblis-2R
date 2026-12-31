// iblis: std:c++17
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Array_1402201C0;
void sub_00000001402201C0(Array_1402201C0* pThis, Array_1402201C0* pOther);   // 0x00000001402201C0

struct Array_1402201C0
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aInline[0x28];                     // 0x18

    Array_1402201C0(const Array_1402201C0& tOther)
        : pData(aInline), nSize(0), nCapacity(0x8000000000000003)
    {
        sub_00000001402201C0(this, (Array_1402201C0*)&tOther);
    }
};

struct Element_14027F5D0
{
    unsigned long long aWords[3];
};
struct Iterator_14027F5D0
{
    Element_14027F5D0* p;                   // 0x00
};
template<class It> inline void Copy(It tFirst, It tLast, Element_14027F5D0* pDest)
{
    for (; tFirst.p != tLast.p; ++tFirst.p, ++pDest)
        *pDest = *tFirst.p;
}

// Up to three elements in place; the capacity's top bit says that the array doesn't own its storage.
struct Array_14027F5D0
{
    Element_14027F5D0* pData;               // 0x00
    unsigned long long nSize;               // 0x08
    union
    {
        struct
        {
            unsigned long long nCapacity : 63;   // 0x10
            unsigned long long bNotOwned : 1;
        };
        unsigned long long nCapacityWord;
    };
    Element_14027F5D0 aInline[3];           // 0x18

    Array_14027F5D0(const Array_14027F5D0& tOther)
    {
        nSize = 0;
        pData = aInline;
        nCapacityWord = 0x8000000000000003;
        Take(const_cast<Array_14027F5D0&>(tOther));
    }
    Element_14027F5D0* begin() const { return pData; }
    Element_14027F5D0* end() const { return pData + nSize; }
    __forceinline void Take(Array_14027F5D0& tOther)
    {
        if (!tOther.bNotOwned)
        {
            pData = tOther.pData;
            bNotOwned = 0;
            nSize = tOther.nSize;
            nCapacity = tOther.nCapacity;
            tOther.pData = nullptr;
            tOther.nSize = 0;
            tOther.nCapacity = 0;
            return;
        }
        nSize = 0;
        const Iterator_14027F5D0 tFirst = { tOther.pData };
        const Iterator_14027F5D0 tLast = { tOther.pData + tOther.nSize };
        const unsigned long long nCount = tLast.p - tFirst.p;
        if (nCount > nCapacity || !bNotOwned)
        {
            pData = static_cast<Element_14027F5D0*>(sub_0000000140B3AC60()->Allocate(nCount * sizeof(Element_14027F5D0), 16));
            bNotOwned = 0;
            nCapacity = nCount;
        }
        Copy(tFirst, tLast, pData);
        nSize = nCount;
    }
};

struct Record_14027F5D0
{
    int n00;                                // 0x00
    int n04;                                // 0x04
    int n08;                                // 0x08
    int n0C;                                // 0x0C
    int n10;                                // 0x10
    int n14;                                // 0x14
    int n18;                                // 0x18
    int n1C;                                // 0x1C
    int n20;                                // 0x20
    Array_14027F5D0 tFirst;                 // 0x28
    int n88;                                // 0x88
    int n8C;                                // 0x8C
    Array_1402201C0 tSecond;                // 0x90

    Record_14027F5D0(const Record_14027F5D0& tOther);
};

// Copies a record; its two arrays take over the storage of the other's when that is on the heap.
// 0x000000014027F5D0
Record_14027F5D0::Record_14027F5D0(const Record_14027F5D0& tOther)
    : n00(tOther.n00), n04(tOther.n04), n08(tOther.n08), n0C(tOther.n0C), n10(tOther.n10), n14(tOther.n14), n18(tOther.n18),
      n1C(tOther.n1C), n20(tOther.n20), tFirst(tOther.tFirst), n88(tOther.n88), n8C(tOther.n8C), tSecond(tOther.tSecond)
{
}
