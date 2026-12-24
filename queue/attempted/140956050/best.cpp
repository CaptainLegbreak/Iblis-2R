// Swaps the global array of 0x58-byte entries g_0000000141D63FF0 with another. Two heap buffers just trade places;
// when either array uses storage it doesn't own, the entries are swapped where both fit, or moved through a new heap
// buffer where they don't.
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct AllocatorVtbl_140956050
{
    void* pSlot0;
    void* (*pfAllocate)(IAllocator_415AEB00* pThis, unsigned long long nSize, unsigned long long nAlignment);   // 0x08
    void* pSlot2;
    void* pSlot3;
    void (*pfFree)(IAllocator_415AEB00* pThis, void* pMemory);   // 0x20
};
struct IAllocator_415AEB00
{
    AllocatorVtbl_140956050* pVtbl;
};

inline void* Allocate_140956050(unsigned long long nSize)
{
    IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
    auto pfAllocate = pAllocator->pVtbl->pfAllocate;
    return pfAllocate(pAllocator, nSize, 16);
}

struct Owner
{
    char aData[0x58];
};

struct Element_00000001409562E0;
Element_00000001409562E0* sub_00000001409562E0(Element_00000001409562E0* pFirst, Element_00000001409562E0* pLast, Element_00000001409562E0* pDest);   // 0x00000001409562E0
struct Record_140956730;
void sub_0000000140956570(Record_140956730* pLeft, Record_140956730* pRight);   // 0x0000000140956570
void sub_0000000140955570(Owner* self);   // 0x0000000140955570

inline void Move_140956050(Owner* pFirst, Owner* pLast, Owner* pDest)
{
    sub_00000001409562E0((Element_00000001409562E0*)pFirst, (Element_00000001409562E0*)pLast, (Element_00000001409562E0*)pDest);
}

template <class T> inline void Swap_140956050(T& a, T& b)
{
    T t = a;
    a = b;
    b = t;
}

struct Array_14152F650
{
    Owner* pData;                     // 0x00
    unsigned long long nCount;                  // 0x08
    union
    {
        struct
        {
            unsigned long long nCapacity : 63;  // 0x10
            unsigned long long bNotOwned : 1;
        };
        long long nWord;                        // 0x10: negative when the storage isn't owned
    };
    bool Owns() const { return nWord >= 0; }
};

extern Array_14152F650 g_0000000141D63FF0;   // 0x0000000141D63FF0

__forceinline void SwapArrays_140956050(Array_14152F650* pA, Array_14152F650* pB)
{
    Array_14152F650& a = *pA;
    Array_14152F650& b = *pB;
    if (a.Owns() && b.Owns())
    {
        Swap_140956050(a.pData, b.pData);
        Swap_140956050(a.nCount, b.nCount);
        unsigned long long nCapacity = a.nCapacity;
        a.nCapacity = b.nCapacity;
        b.nCapacity = nCapacity;
        return;
    }
    Array_14152F650& tSmall = b.nCount > a.nCount ? a : b;
    Array_14152F650& tLarge = b.nCount > a.nCount ? b : a;
    if (a.nCount <= b.nCapacity && b.nCount <= a.nCapacity)
    {
        Owner* pLarge = tLarge.pData;
        for (Owner* p = tSmall.pData, *pEnd = tSmall.pData + tSmall.nCount; p != pEnd; ++p, ++pLarge)
            sub_0000000140956570((Record_140956730*)p, (Record_140956730*)pLarge);
        Move_140956050(pLarge, tLarge.pData + tLarge.nCount, tSmall.pData + tSmall.nCount);
        for (Owner* p = pLarge, *pEnd = tLarge.pData + tLarge.nCount; p != pEnd; ++p)
            sub_0000000140955570(p);
    }
    else if (!tLarge.Owns())
    {
        unsigned long long nCount = tLarge.nCount;
        Owner* pNew = (Owner*)Allocate_140956050(nCount * sizeof(Owner));
        Move_140956050(tLarge.pData, tLarge.pData + tLarge.nCount, pNew);
        Move_140956050(tSmall.pData, tSmall.pData + tSmall.nCount, tLarge.pData);
        if (tSmall.Owns())
        {
            Owner* pOld = tSmall.pData;
            IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
            pAllocator->pVtbl->pfFree(pAllocator, pOld);
        }
        tSmall.pData = pNew;
        tSmall.bNotOwned = 0;
        tSmall.nCapacity = tLarge.nCount;
    }
    else
    {
        unsigned long long nCount = tSmall.nCount;
        Owner* pNew = (Owner*)Allocate_140956050(nCount * sizeof(Owner));
        Move_140956050(tSmall.pData, tSmall.pData + tSmall.nCount, pNew);
        tSmall.pData = tLarge.pData;
        tSmall.bNotOwned = 0;
        tSmall.nCapacity = tLarge.nCapacity;
        tLarge.bNotOwned = 0;
        tLarge.pData = pNew;
        tLarge.nCapacity = tSmall.nCount;
    }
    Swap_140956050(a.nCount, b.nCount);
}

// 0x0000000140956050
void sub_0000000140956050(void* pUnused, Array_14152F650* pOther)
{
    SwapArrays_140956050(&g_0000000141D63FF0, pOther);
}
