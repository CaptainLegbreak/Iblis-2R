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

struct Element_140909440;
struct Array_140909440
{
    Element_140909440* pData;               // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity;           // 0x10

    Array_140909440& Assign_140909440(const Array_140909440& rOther);   // 0x0000000140909440
};
struct Span_140845A80;
struct Array_140845A80
{
    Array_140845A80(const Span_140845A80& tFrom);   // 0x0000000140845A80

    Element_140909440* pData;               // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
};
struct Entry_140908060
{
    int nKey;                               // 0x00
    Array_140909440 tList;                  // 0x08

    __forceinline Entry_140908060(const Entry_140908060& tOther) : nKey(tOther.nKey)
    {
        new (&tList) Array_140845A80(reinterpret_cast<const Span_140845A80&>(tOther.tList));
    }
    __forceinline Entry_140908060& operator=(const Entry_140908060& tOther)
    {
        nKey = tOther.nKey;
        tList.Assign_140909440(tOther.tList);
        return *this;
    }
};
struct Element_140843D40;
void sub_0000000140843D40(Element_140843D40* pFirst, Element_140843D40* pLast);   // 0x0000000140843D40

struct Vector_140908060
{
    Entry_140908060* pData;                 // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline Entry_140908060* CopyRange(const Entry_140908060* p, const Entry_140908060* pEnd, Entry_140908060* pTo)
    {
        for (; p != pEnd; ++pTo, ++p)
            *pTo = *p;
        return pTo;
    }
    static __forceinline Entry_140908060* ConstructRange(const Entry_140908060* p, const Entry_140908060* pEnd, Entry_140908060* pTo)
    {
        for (; p != pEnd; ++pTo, ++p)
            new (pTo) Entry_140908060(*p);
        return pTo;
    }
    static __forceinline void DestroyRange(Entry_140908060* p, Entry_140908060* pEnd)
    {
        sub_0000000140843D40(reinterpret_cast<Element_140843D40*>(p), reinterpret_cast<Element_140843D40*>(pEnd));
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
    Vector_140908060& operator=(const Vector_140908060& tOther);
};

// Copies a list of keyed lists, reusing the storage when it is large enough.
// 0x0000000140908060
Vector_140908060& Vector_140908060::operator=(const Vector_140908060& tOther)
{
    if (this != &tOther)
    {
        if (tOther.nSize <= nSize)
        {
            Entry_140908060* const pEnd = CopyRange(tOther.pData, tOther.pData + tOther.nSize, pData);
            DestroyRange(pEnd, pData + nSize);
            nSize = tOther.nSize;
        }
        else if (tOther.nSize <= nCapacity)
        {
            Entry_140908060* const pEnd = CopyRange(tOther.pData, tOther.pData + nSize, pData);
            ConstructRange(tOther.pData + nSize, tOther.pData + tOther.nSize, pEnd);
            nSize = tOther.nSize;
        }
        else
        {
            DestroyRange(pData, pData + nSize);
            FreeData();
            Entry_140908060* const pNew = static_cast<Entry_140908060*>(Allocate(tOther.nSize * sizeof(Entry_140908060), 8));
            ConstructRange(tOther.pData, tOther.pData + tOther.nSize, pNew);
            nSize = tOther.nSize;
            const unsigned long long nNew = tOther.nSize & 0x7FFFFFFFFFFFFFFFull;
            pData = pNew;
            *reinterpret_cast<unsigned long long*>(&reinterpret_cast<unsigned long long*>(this)[2]) = nNew;
        }
    }
    return *this;
}
