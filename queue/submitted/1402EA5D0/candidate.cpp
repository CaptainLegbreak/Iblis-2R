// iblis: std:c++17
#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10, top bit set: pData is the buffer below
    char aBuffer[16];                       // 0x18

    String_1400357E0(const String_1400357E0& t) { sub_000000014005CDB0(this, t.pData, t.nSize); }

    ~String_1400357E0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
    String_1400357E0& operator=(const String_1400357E0& t) { return assign(t.pData, t.nSize); }
};

struct Entry_1402C4BD0
{
    int nKey;                               // 0x00
    String_1400357E0 tName;                 // 0x08
    String_1400357E0 tValue;                // 0x30
};
void sub_00000001402C4BD0(Entry_1402C4BD0* pFirst, Entry_1402C4BD0* pLast);   // 0x00000001402C4BD0

template <class T> __forceinline T* AllocateItems(unsigned long long nCount)
{
    return (T*)sub_0000000140B3AC60()->Allocate(nCount * sizeof(T), 16);
}
template <class T> __forceinline T* CopyRange(const T* pFirst, const T* pLast, T* pDest)
{
    for (; pFirst != pLast; ++pDest, ++pFirst)
        *pDest = *pFirst;
    return pDest;
}
template <class T> __forceinline T* ConstructRange(const T* pFirst, const T* pLast, T* pDest)
{
    for (; pFirst != pLast; ++pDest, ++pFirst)
        new (pDest) T(*pFirst);
    return pDest;
}
__forceinline void DestroyRange(Entry_1402C4BD0* pFirst, Entry_1402C4BD0* pLast)
{
    sub_00000001402C4BD0(pFirst, pLast);
}

// A growable array; the top bit of the capacity word marks storage that it does not own.
struct IdList_1402EA5D0
{
    Entry_1402C4BD0* pData;               // 0x00
    unsigned long long nSize;               // 0x08
    union
    {
        long long nCapacityWord;            // 0x10
        struct
        {
            unsigned long long nCapacity : 63;
            unsigned long long bNotOwned : 1;
        };
    };

    IdList_1402EA5D0& operator=(const IdList_1402EA5D0& tOther);
};

// Copy assignment: reuses the storage when it is large enough, and otherwise replaces it with one of the exact size.
// 0x00000001402EA5D0
IdList_1402EA5D0& IdList_1402EA5D0::operator=(const IdList_1402EA5D0& tOther)
{
    if (this != &tOther)
    {
        if (tOther.nSize <= nSize)
        {
            Entry_1402C4BD0* pEnd = CopyRange(tOther.pData, tOther.pData + tOther.nSize, pData);
            DestroyRange(pEnd, pData + nSize);
            nSize = tOther.nSize;
        }
        else if (tOther.nSize <= nCapacity)
        {
            Entry_1402C4BD0* pEnd = CopyRange(tOther.pData, tOther.pData + nSize, pData);
            ConstructRange(tOther.pData + nSize, tOther.pData + tOther.nSize, pEnd);
            nSize = tOther.nSize;
        }
        else
        {
            DestroyRange(pData, pData + nSize);
            if (nCapacityWord >= 0)
            {
                void* pMemory = pData;
                sub_0000000140B3AC60()->Free(pMemory);
                pData = nullptr;
            }
            Entry_1402C4BD0* pNew = AllocateItems<Entry_1402C4BD0>(tOther.nSize);
            ConstructRange(tOther.pData, tOther.pData + tOther.nSize, pNew);
            nSize = tOther.nSize;
            nCapacity = tOther.nSize;
            bNotOwned = 0;
            pData = pNew;
        }
    }
    return *this;
}
