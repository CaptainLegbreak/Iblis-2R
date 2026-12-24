// Swaps the global array of 0x58-byte entries g_0000000141E532A0 with another. Two heap buffers just trade places;
// when either array uses storage it doesn't own, the entries are swapped where both fit, or moved through a new heap
// buffer where they don't.
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct AllocatorVtbl_1409C8C60
{
    void* pSlot0;
    void* (*pfAllocate)(IAllocator_415AEB00* pThis, unsigned long long nSize, unsigned long long nAlignment);   // 0x08
    void* pSlot2;
    void* pSlot3;
    void (*pfFree)(IAllocator_415AEB00* pThis, void* pMemory);   // 0x20
};
struct IAllocator_415AEB00
{
    AllocatorVtbl_1409C8C60* pVtbl;
};

inline void* Allocate_1409C8C60(unsigned long long nSize)
{
    IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
    auto pfAllocate = pAllocator->pVtbl->pfAllocate;
    return pfAllocate(pAllocator, nSize, 16);
}

struct Owner
{
    char aData[0x58];
};

struct Element_00000001409C8EF0;
Element_00000001409C8EF0* sub_00000001409C8EF0(Element_00000001409C8EF0* pFirst, Element_00000001409C8EF0* pLast, Element_00000001409C8EF0* pDest);   // 0x00000001409C8EF0
struct Record_1409C9340;
void sub_00000001409C9180(Record_1409C9340* pLeft, Record_1409C9340* pRight);   // 0x00000001409C9180
void sub_00000001409C8180(Owner* self);   // 0x00000001409C8180

inline void Move_1409C8C60(Owner* pFirst, Owner* pLast, Owner* pDest)
{
    sub_00000001409C8EF0((Element_00000001409C8EF0*)pFirst, (Element_00000001409C8EF0*)pLast, (Element_00000001409C8EF0*)pDest);
}

template <class T> inline void Swap_1409C8C60(T& a, T& b)
{
    T t = a;
    a = b;
    b = t;
}

struct Array_1415BDDF0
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

extern Array_1415BDDF0 g_0000000141E532A0;   // 0x0000000141E532A0

__forceinline void SwapArrays_1409C8C60(Array_1415BDDF0* pA, Array_1415BDDF0* pB)
{
    Array_1415BDDF0& a = *pA;
    Array_1415BDDF0& b = *pB;
    if (a.Owns() && b.Owns())
    {
        Swap_1409C8C60(a.pData, b.pData);
        Swap_1409C8C60(a.nCount, b.nCount);
        unsigned long long nCapacity = a.nCapacity;
        a.nCapacity = b.nCapacity;
        b.nCapacity = nCapacity;
        return;
    }
    Array_1415BDDF0& tSmall = b.nCount > a.nCount ? a : b;
    Array_1415BDDF0& tLarge = b.nCount > a.nCount ? b : a;
    if (a.nCount <= b.nCapacity && b.nCount <= a.nCapacity)
    {
        Owner* pLarge = tLarge.pData;
        for (Owner* p = tSmall.pData, *pEnd = tSmall.pData + tSmall.nCount; p != pEnd; ++p, ++pLarge)
            sub_00000001409C9180((Record_1409C9340*)p, (Record_1409C9340*)pLarge);
        Move_1409C8C60(pLarge, tLarge.pData + tLarge.nCount, tSmall.pData + tSmall.nCount);
        for (Owner* p = pLarge, *pEnd = tLarge.pData + tLarge.nCount; p != pEnd; ++p)
            sub_00000001409C8180(p);
    }
    else if (!tLarge.Owns())
    {
        unsigned long long nCount = tLarge.nCount;
        Owner* pNew = (Owner*)Allocate_1409C8C60(nCount * sizeof(Owner));
        Move_1409C8C60(tLarge.pData, tLarge.pData + tLarge.nCount, pNew);
        Move_1409C8C60(tSmall.pData, tSmall.pData + tSmall.nCount, tLarge.pData);
        if (tSmall.Owns())
        {
            Owner* pOld = tSmall.pData;
            IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
            pAllocator->pVtbl->pfFree(pAllocator, pOld);
        }
        tSmall.pData = pNew;
        tSmall.bNotOwned = 0;
        tSmall.nCapacity = tLarge.nCount;
    }
    else
    {
        unsigned long long nCount = tSmall.nCount;
        Owner* pNew = (Owner*)Allocate_1409C8C60(nCount * sizeof(Owner));
        Move_1409C8C60(tSmall.pData, tSmall.pData + tSmall.nCount, pNew);
        tSmall.pData = tLarge.pData;
        tSmall.bNotOwned = 0;
        tSmall.nCapacity = tLarge.nCapacity;
        tLarge.bNotOwned = 0;
        tLarge.pData = pNew;
        tLarge.nCapacity = tSmall.nCount;
    }
    Swap_1409C8C60(a.nCount, b.nCount);
}

// 0x00000001409C8C60
void sub_00000001409C8C60(void* pUnused, Array_1415BDDF0* pOther)
{
    SwapArrays_1409C8C60(&g_0000000141E532A0, pOther);
}
