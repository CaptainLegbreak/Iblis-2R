// iblis: std:c++17
#include <new>
struct IMemory_1408A9550
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern void** g_0000000141C1DCD0;   // 0x0000000141C1DCD0

struct Entry_140895FA0
{
    char _unk0x00[0x98];
};
struct Array_140896F00
{
    Array_140896F00& Assign_140896F00(const Array_140896F00& rOther);   // 0x0000000140896F00
};
struct ItemVector_14085AB20;
ItemVector_14085AB20* sub_000000014085AB20(const ItemVector_14085AB20* pFirst, const ItemVector_14085AB20* pLast, ItemVector_14085AB20* pDest);   // 0x000000014085AB20
struct Element_140548770;
void sub_0000000140548770(Element_140548770* pFirst, Element_140548770* pLast);   // 0x0000000140548770

struct Vector_140895FA0
{
    Entry_140895FA0* pData;                 // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline Entry_140895FA0* CopyRange(const Entry_140895FA0* p, const Entry_140895FA0* pEnd, Entry_140895FA0* pTo)
    {
        for (; p != pEnd; ++pTo, ++p)
            reinterpret_cast<Array_140896F00*>(pTo)->Assign_140896F00(reinterpret_cast<const Array_140896F00&>(*p));
        return pTo;
    }
    static __forceinline void DestroyRange(Entry_140895FA0* p, Entry_140895FA0* pEnd)
    {
        sub_0000000140548770(reinterpret_cast<Element_140548770*>(p), reinterpret_cast<Element_140548770*>(pEnd));
    }
    static __forceinline void* Allocate(unsigned long long nBytes, unsigned long long nAlignment)
    {
        return !nBytes ? nullptr : reinterpret_cast<IMemory_1408A9550*>((IMemory_1408A9550**)&g_0000000141C1DCD0)->Allocate(nBytes, nAlignment);
    }
    __forceinline void FreeData()
    {
        if (!bNotOwned)
        {
            if (pData)
                reinterpret_cast<IMemory_1408A9550*>((IMemory_1408A9550**)&g_0000000141C1DCD0)->Free(pData);
            pData = nullptr;
        }
    }
    Vector_140895FA0& operator=(const Vector_140895FA0& tOther);
};

// Copies a list of entries, reusing the storage when it is large enough.
// 0x0000000140895FA0
Vector_140895FA0& Vector_140895FA0::operator=(const Vector_140895FA0& tOther)
{
    if (this != &tOther)
    {
        if (tOther.nSize <= nSize)
        {
            Entry_140895FA0* const pEnd = CopyRange(tOther.pData, tOther.pData + tOther.nSize, pData);
            DestroyRange(pEnd, pData + nSize);
            nSize = tOther.nSize;
        }
        else if (tOther.nSize <= nCapacity)
        {
            Entry_140895FA0* const pEnd = CopyRange(tOther.pData, tOther.pData + nSize, pData);
            sub_000000014085AB20(reinterpret_cast<const ItemVector_14085AB20*>(tOther.pData + nSize), reinterpret_cast<const ItemVector_14085AB20*>(tOther.pData + tOther.nSize), reinterpret_cast<ItemVector_14085AB20*>(pEnd));
            nSize = tOther.nSize;
            // non-original: a loop that runs once and does nothing, to steer the order of two registers in an address
            for (int nOnce = 1; nOnce; --nOnce) {}
        }
        else
        {
            DestroyRange(pData, pData + nSize);
            FreeData();
            Entry_140895FA0* const pNew = static_cast<Entry_140895FA0*>(Allocate(tOther.nSize * sizeof(Entry_140895FA0), 8));
            sub_000000014085AB20(reinterpret_cast<const ItemVector_14085AB20*>(tOther.pData), reinterpret_cast<const ItemVector_14085AB20*>(tOther.pData + tOther.nSize), reinterpret_cast<ItemVector_14085AB20*>(pNew));
            nSize = tOther.nSize;
            const unsigned long long nNew = tOther.nSize & 0x7FFFFFFFFFFFFFFFull;
            // non-original: a loop that runs once and does nothing, to steer the order of two registers in an address
            for (int nOnce = 1; nOnce; --nOnce) {}
            pData = pNew;
            *reinterpret_cast<unsigned long long*>(&reinterpret_cast<unsigned long long*>(this)[2]) = nNew;
        }
    }
    return *this;
}
