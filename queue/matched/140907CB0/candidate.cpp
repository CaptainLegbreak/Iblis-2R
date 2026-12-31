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

struct Vector_140908FA0
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10

    Vector_140908FA0& operator=(const Vector_140908FA0& tOther);   // 0x0000000140908FA0
};
struct Entry_140907CB0
{
    int nKey;                               // 0x00
    Vector_140908FA0 tList;                 // 0x08

    __forceinline Entry_140907CB0& operator=(const Entry_140907CB0& tOther)
    {
        nKey = tOther.nKey;
        tList = tOther.tList;
        return *this;
    }
};
struct Entry_140908770;
Entry_140908770* sub_0000000140908770(const Entry_140908770* pFirst, const Entry_140908770* pLast, Entry_140908770* pDest);   // 0x0000000140908770
struct Element_1409071A0;
void sub_00000001409071A0(Element_1409071A0* pFirst, Element_1409071A0* pLast);   // 0x00000001409071A0

struct Vector_140907CB0
{
    Entry_140907CB0* pData;                 // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline Entry_140907CB0* CopyRange(const Entry_140907CB0* p, const Entry_140907CB0* pEnd, Entry_140907CB0* pTo)
    {
        for (; p != pEnd; ++pTo, ++p)
            *pTo = *p;
        return pTo;
    }
    static __forceinline void DestroyRange(Entry_140907CB0* p, Entry_140907CB0* pEnd)
    {
        sub_00000001409071A0(reinterpret_cast<Element_1409071A0*>(p), reinterpret_cast<Element_1409071A0*>(pEnd));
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
    Vector_140907CB0& operator=(const Vector_140907CB0& tOther);
};

// Copies a list of keyed lists, reusing the storage when it is large enough.
// 0x0000000140907CB0
Vector_140907CB0& Vector_140907CB0::operator=(const Vector_140907CB0& tOther)
{
    if (this != &tOther)
    {
        if (tOther.nSize <= nSize)
        {
            Entry_140907CB0* const pEnd = CopyRange(tOther.pData, tOther.pData + tOther.nSize, pData);
            DestroyRange(pEnd, pData + nSize);
            nSize = tOther.nSize;
        }
        else if (tOther.nSize <= nCapacity)
        {
            Entry_140907CB0* const pEnd = CopyRange(tOther.pData, tOther.pData + nSize, pData);
            sub_0000000140908770(reinterpret_cast<const Entry_140908770*>(tOther.pData + nSize), reinterpret_cast<const Entry_140908770*>(tOther.pData + tOther.nSize), reinterpret_cast<Entry_140908770*>(pEnd));
            nSize = tOther.nSize;
        }
        else
        {
            DestroyRange(pData, pData + nSize);
            FreeData();
            Entry_140907CB0* const pNew = static_cast<Entry_140907CB0*>(Allocate(tOther.nSize * sizeof(Entry_140907CB0), 8));
            sub_0000000140908770(reinterpret_cast<const Entry_140908770*>(tOther.pData), reinterpret_cast<const Entry_140908770*>(tOther.pData + tOther.nSize), reinterpret_cast<Entry_140908770*>(pNew));
            nSize = tOther.nSize;
            const unsigned long long nNew = tOther.nSize & 0x7FFFFFFFFFFFFFFFull;
            pData = pNew;
            *reinterpret_cast<unsigned long long*>(&reinterpret_cast<unsigned long long*>(this)[2]) = nNew;
        }
    }
    return *this;
}
