// iblis: std:c++17
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
extern void** g_0000000141D0CEA0;   // 0x0000000141D0CEA0

struct __declspec(align(16)) Block_000000014099FFA0
{
    unsigned char aBytes[0x140];
};

// 0x150 bytes: a pointer and a 0x140-byte block.
struct Element_000000014099FFA0
{
    void* p00;                          // 0x00
    Block_000000014099FFA0 tBlock;      // 0x10

    Element_000000014099FFA0& operator=(const Element_000000014099FFA0& tOther)
    {
        p00 = tOther.p00;
        tBlock = tOther.tBlock;
        return *this;
    }
};

typedef Element_000000014099FFA0 Entry_1409A02F0;

// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_1409A02F0
{
    Entry_1409A02F0* pFirst;                        // 0x00
    Entry_1409A02F0* pAssign;                       // 0x08
    Entry_1409A02F0* pLast;                         // 0x10
};

struct Vector_1409A02F0
{
    Entry_1409A02F0* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    Gap_1409A02F0 InsertGap(Entry_1409A02F0* const& pPosition, const unsigned long long n);
};

extern Vector_1409A02F0 g_0000000141E527A8;   // 0x0000000141E527A8

void* sub_000000014099FF30(void* pTable, unsigned long long nMinimum);   // 0x000000014099FF30
// 0x000000014099FFA0
static __declspec(noinline) Entry_1409A02F0* sub_000000014099FFA0(const Entry_1409A02F0* pFirst, const Entry_1409A02F0* pLast, Entry_1409A02F0* pDest)
{
    for (; pFirst != pLast; ++pDest, ++pFirst)
        *pDest = *pFirst;
    return pDest;
}

typedef void (*FreeFunc_1409A02F0)(void* pAllocator, void* pMemory);

static __forceinline void MoveBackward_1409A02F0(Entry_1409A02F0* pFirst, Entry_1409A02F0* pLast, Entry_1409A02F0* pTo)
{
    
    while (pLast != pFirst)
        *--pTo = *--pLast;
}

// Makes room for one element at a position of the global table, growing it when it is full, and says which slots the
// caller fills.
__forceinline Gap_1409A02F0 Vector_1409A02F0::InsertGap(Entry_1409A02F0* const& pPosition, unsigned long long n)
{
    
    Gap_1409A02F0 tGap;
    Entry_1409A02F0* pBegin = this->pData; unsigned long long nIndex = pPosition - pBegin; unsigned long long nOldSize = this->nSize;
    this->nSize += n; unsigned long long nNew = this->nSize;
    
    if (nNew <= this->nCapacity)
    {
        if (nIndex + n < nOldSize)
        {
            sub_000000014099FFA0(this->pData + (nOldSize - n), this->pData + nOldSize, this->pData + nOldSize);
            MoveBackward_1409A02F0(pPosition, this->pData + (nOldSize - n), this->pData + nOldSize);
            tGap.pFirst = pPosition; _ReadWriteBarrier();
            tGap.pAssign = pPosition + n;
            tGap.pLast = pPosition + n;
        }
        else
        {
            sub_000000014099FFA0(pPosition, this->pData + nOldSize, this->pData + (nIndex + n));
            tGap.pFirst = pPosition;
            tGap.pAssign = this->pData + nOldSize;
            tGap.pLast = this->pData + (nIndex + n);
        }
    }
    else
    {
        Entry_1409A02F0* pNew = (Entry_1409A02F0*)sub_000000014099FF30(nullptr, nNew);
        Entry_1409A02F0* pFirst = sub_000000014099FFA0(this->pData, pPosition, pNew);
        sub_000000014099FFA0(pPosition, this->pData + nOldSize, pFirst + n);
        if (*(long long*)((char*)this + 0x10) >= 0 && this->pData)
            ((FreeFunc_1409A02F0)g_0000000141D0CEA0[4])(&g_0000000141D0CEA0, this->pData);
        this->pData = pNew;
        this->bNotOwned = 0;
        tGap.pFirst = pFirst;
        tGap.pAssign = pFirst;
        tGap.pLast = pFirst + n;
    }
    return tGap;
}

struct Dummy_1409A02F0 { Gap_1409A02F0 InsertGap(Entry_1409A02F0* pPosition); };
// 0x00000001409A02F0
Gap_1409A02F0 Dummy_1409A02F0::InsertGap(Entry_1409A02F0* pPosition)
{
    unsigned long long n = 1;
    return g_0000000141E527A8.InsertGap(pPosition, n);
}
