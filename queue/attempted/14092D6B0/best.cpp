// iblis: std:c++17
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
extern void** g_0000000141C1DCD0;   // 0x0000000141C1DCD0

struct __declspec(align(16)) Block_000000014092D360
{
    unsigned char aBytes[0x140];
};

// 0x150 bytes: a pointer and a 0x140-byte block.
struct Element_000000014092D360
{
    void* p00;                          // 0x00
    Block_000000014092D360 tBlock;      // 0x10

    Element_000000014092D360& operator=(const Element_000000014092D360& tOther)
    {
        p00 = tOther.p00;
        tBlock = tOther.tBlock;
        return *this;
    }
};

typedef Element_000000014092D360 Entry_14092D6B0;

// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_14092D6B0
{
    Entry_14092D6B0* pFirst;                        // 0x00
    Entry_14092D6B0* pAssign;                       // 0x08
    Entry_14092D6B0* pLast;                         // 0x10
};

struct Vector_14092D6B0
{
    Entry_14092D6B0* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    Gap_14092D6B0 InsertGap(Entry_14092D6B0* const& pPosition, const unsigned long long n);
};

extern Vector_14092D6B0 g_0000000141D63238;   // 0x0000000141D63238

void* sub_000000014092D2F0(void* pTable, unsigned long long nMinimum);   // 0x000000014092D2F0
// 0x000000014092D360
static __declspec(noinline) Entry_14092D6B0* sub_000000014092D360(const Entry_14092D6B0* pFirst, const Entry_14092D6B0* pLast, Entry_14092D6B0* pDest)
{
    for (; pFirst != pLast; ++pDest, ++pFirst)
        *pDest = *pFirst;
    return pDest;
}

typedef void (*FreeFunc_14092D6B0)(void* pAllocator, void* pMemory);

static __forceinline void MoveBackward_14092D6B0(Entry_14092D6B0* pFirst, Entry_14092D6B0* pLast, Entry_14092D6B0* pTo)
{
    
    while (pLast != pFirst)
        *--pTo = *--pLast;
}

// Makes room for one element at a position of the global table, growing it when it is full, and says which slots the
// caller fills.
__forceinline Gap_14092D6B0 Vector_14092D6B0::InsertGap(Entry_14092D6B0* const& pPosition, unsigned long long n)
{
    
    Gap_14092D6B0 tGap;
    Entry_14092D6B0* pBegin = this->pData; unsigned long long nIndex = pPosition - pBegin; unsigned long long nOldSize = this->nSize;
    this->nSize += n; unsigned long long nNew = this->nSize;
    
    if (nNew <= this->nCapacity)
    {
        if (nIndex + n < nOldSize)
        {
            sub_000000014092D360(this->pData + (nOldSize - n), this->pData + nOldSize, this->pData + nOldSize);
            MoveBackward_14092D6B0(pPosition, this->pData + (nOldSize - n), this->pData + nOldSize);
            tGap.pFirst = pPosition; _ReadWriteBarrier();
            tGap.pAssign = pPosition + n;
            tGap.pLast = pPosition + n;
        }
        else
        {
            sub_000000014092D360(pPosition, this->pData + nOldSize, this->pData + (nIndex + n));
            tGap.pFirst = pPosition;
            tGap.pAssign = this->pData + nOldSize;
            tGap.pLast = this->pData + (nIndex + n);
        }
    }
    else
    {
        Entry_14092D6B0* pNew = (Entry_14092D6B0*)sub_000000014092D2F0(nullptr, nNew);
        Entry_14092D6B0* pFirst = sub_000000014092D360(this->pData, pPosition, pNew);
        sub_000000014092D360(pPosition, this->pData + nOldSize, pFirst + n);
        if (*(long long*)((char*)this + 0x10) >= 0 && this->pData)
            ((FreeFunc_14092D6B0)g_0000000141C1DCD0[4])(&g_0000000141C1DCD0, this->pData);
        this->pData = pNew;
        this->bNotOwned = 0;
        tGap.pFirst = pFirst;
        tGap.pAssign = pFirst;
        tGap.pLast = pFirst + n;
    }
    return tGap;
}

struct Dummy_14092D6B0 { Gap_14092D6B0 InsertGap(Entry_14092D6B0* pPosition); };
// 0x000000014092D6B0
Gap_14092D6B0 Dummy_14092D6B0::InsertGap(Entry_14092D6B0* pPosition)
{
    unsigned long long n = 1;
    return g_0000000141D63238.InsertGap(pPosition, n);
}
