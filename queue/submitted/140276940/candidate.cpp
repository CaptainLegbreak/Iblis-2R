// iblis: std:c++17
#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Element_140276940
{
    int a[7];                               // 0x00
};
struct Iterator_140276940
{
    Element_140276940* p;                   // 0x00
};
template<class It> inline void Copy(It tFirst, It tLast, Element_140276940* pDest)
{
    for (; tFirst.p != tLast.p; ++tFirst.p, ++pDest)
        *pDest = *tFirst.p;
}
// The capacity's top bit says that the array doesn't own its storage.
struct Array_140276940
{
    union
    {
        Element_140276940* pData;           // 0x00
        unsigned long long nDataWord;       // the same as a number: the original loads it once for each way below
    };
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

    __forceinline Array_140276940(Array_140276940& tOther)
    {
        pData = nullptr;
        nSize = 0;
        nCapacityWord = 0;
        Take(tOther);
    }
    __forceinline void Take(Array_140276940& tOther)
    {
        if (!tOther.bNotOwned)
        {
            nDataWord = tOther.nDataWord;
            bNotOwned = 0;
            nSize = tOther.nSize;
            nCapacity = tOther.nCapacity;
            tOther.pData = nullptr;
            tOther.nSize = 0;
            tOther.nCapacity = 0;
            return;
        }
        nSize = 0;
        const Iterator_140276940 tFirst = { tOther.pData };
        const Iterator_140276940 tLast = { tOther.pData + tOther.nSize };
        unsigned long long nWanted = tLast.p - tFirst.p;
        unsigned long long& nCount = nWanted;   // non-original: held by reference, which decides an operand's order
        if (nCount > nCapacity || !bNotOwned)
        {
            pData = static_cast<Element_140276940*>(sub_0000000140B3AC60()->Allocate(nCount * sizeof(Element_140276940), 16));
            bNotOwned = 0;
            nCapacity = nCount;
        }
        Copy(tFirst, tLast, pData);
        nSize = nCount;
    }
};
struct Code_140276940
{
    char a[12];                             // 0x00
};
struct Record_140276940
{
    unsigned short n00;                     // 0x00
    unsigned short n02;                     // 0x02
    unsigned short n04;                     // 0x04
    unsigned short n06;                     // 0x06
    int n08;                                // 0x08
    int n0C;                                // 0x0C
    int n10;                                // 0x10
    int n14;                                // 0x14
    int n18;                                // 0x18
    int n1C;                                // 0x1C
    int n20;                                // 0x20
    char n24;                               // 0x24
    char n25;                               // 0x25
    Code_140276940 t26;                     // 0x26
    Array_140276940 tArray;                 // 0x38

    __forceinline Record_140276940(Record_140276940& t)
        : n00(t.n00), n02(t.n02), n04(t.n04), n06(t.n06), n08(t.n08), n0C(t.n0C), n10(t.n10), n14(t.n14), n18(t.n18), n1C(t.n1C), n20(t.n20),
          n24(t.n24), n25(t.n25), t26(t.t26), tArray(t.tArray)
    {
    }
};
struct Element_140209A00;
void sub_0000000140209A00(Element_140209A00* pFirst, Element_140209A00* pLast);   // 0x0000000140209A00

struct Records_140276940
{
    Record_140276940* pData;                // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10, negative: the memory isn't the array's own
};

inline Record_140276940* MoveAll2(Record_140276940* a, Record_140276940* b, Record_140276940* d) { for (; a != b; ++d, ++a) new (static_cast<void*>(d)) Record_140276940(*a); return d; }
// Moves the array's records to new storage, destroys what is left of them and frees the old memory.
// 0x0000000140276940
void sub_0000000140276940(Records_140276940* pArray, Record_140276940* pTo)
{
    Records_140276940* pHeld = pArray;
    Records_140276940*& rHeld = pHeld;      // non-original: held by reference, the same
    Record_140276940* const pEnd = rHeld->pData + rHeld->nSize;
    MoveAll2(rHeld->pData, pEnd, pTo);
    sub_0000000140209A00(reinterpret_cast<Element_140209A00*>(rHeld->pData), reinterpret_cast<Element_140209A00*>(rHeld->pData + rHeld->nSize));
    if (rHeld->nCapacity >= 0)
    {
        Record_140276940* const pMemory = rHeld->pData;
        sub_0000000140B3AC60()->Free(pMemory);
        rHeld->pData = nullptr;
    }
} 
