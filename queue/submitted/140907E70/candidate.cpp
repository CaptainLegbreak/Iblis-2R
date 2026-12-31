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

struct Vector_1409091F0
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10

    Vector_1409091F0& operator=(const Vector_1409091F0& tOther);   // 0x00000001409091F0
};
struct Entry_140907E70
{
    int nKey;                               // 0x00
    Vector_1409091F0 tList;                 // 0x08

    __forceinline Entry_140907E70& operator=(const Entry_140907E70& tOther)
    {
        nKey = tOther.nKey;
        tList = tOther.tList;
        return *this;
    }
};
struct Entry_1409088A0;
Entry_1409088A0* sub_00000001409088A0(const Entry_1409088A0* pFirst, const Entry_1409088A0* pLast, Entry_1409088A0* pDest);   // 0x00000001409088A0
struct Array_1407D2E40
{
    ~Array_1407D2E40();   // 0x00000001407D2E40
};

struct Vector_140907E70
{
    Entry_140907E70* pData;                 // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline Entry_140907E70* CopyRange(const Entry_140907E70* p, const Entry_140907E70* pEnd, Entry_140907E70* pTo)
    {
        for (; p != pEnd; ++pTo, ++p)
            *pTo = *p;
        return pTo;
    }
    static __forceinline void DestroyRange(Entry_140907E70* p, Entry_140907E70* pEnd)
    {
        for (; p != pEnd; ++p)
            reinterpret_cast<Array_1407D2E40&>(p->tList).~Array_1407D2E40();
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
    Vector_140907E70& operator=(const Vector_140907E70& tOther);
};

// Copies a list of keyed lists, reusing the storage when it is large enough.
// 0x0000000140907E70
Vector_140907E70& Vector_140907E70::operator=(const Vector_140907E70& tOther)
{
    if (this != &tOther)
    {
        if (tOther.nSize <= nSize)
        {
            Entry_140907E70* const pEnd = CopyRange(tOther.pData, tOther.pData + tOther.nSize, pData);
            DestroyRange(pEnd, pData + nSize);
            nSize = tOther.nSize;
        }
        else if (tOther.nSize <= nCapacity)
        {
            Entry_140907E70* const pEnd = CopyRange(tOther.pData, tOther.pData + nSize, pData);
            sub_00000001409088A0(reinterpret_cast<const Entry_1409088A0*>(tOther.pData + nSize), reinterpret_cast<const Entry_1409088A0*>(tOther.pData + tOther.nSize), reinterpret_cast<Entry_1409088A0*>(pEnd));
            nSize = tOther.nSize;
        }
        else
        {
            DestroyRange(pData, pData + nSize);
            FreeData();
            Entry_140907E70* const pNew = static_cast<Entry_140907E70*>(Allocate(tOther.nSize * sizeof(Entry_140907E70), 8));
            sub_00000001409088A0(reinterpret_cast<const Entry_1409088A0*>(tOther.pData), reinterpret_cast<const Entry_1409088A0*>(tOther.pData + tOther.nSize), reinterpret_cast<Entry_1409088A0*>(pNew));
            nSize = tOther.nSize;
            const unsigned long long nNew = tOther.nSize & 0x7FFFFFFFFFFFFFFFull;
            pData = pNew;
            *reinterpret_cast<unsigned long long*>(&reinterpret_cast<unsigned long long*>(this)[2]) = nNew;
        }
    }
    return *this;
}
