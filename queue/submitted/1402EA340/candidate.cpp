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

struct Entry_1402EA340
{
    String_1400357E0 tName;                 // 0x00
    unsigned long long nValue;              // 0x28
};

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
    for (; pFirst != pLast; ++pFirst, ++pDest)
        new (pDest) T(*pFirst);
    return pDest;
}
template <class T> __forceinline void DestroyRange(T* pFirst, T* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        pFirst->~T();
}

// A growable array; the top bit of the capacity word marks storage that it does not own.
struct EntryList_1402EA340
{
    Entry_1402EA340* pData;               // 0x00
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

    EntryList_1402EA340& operator=(const EntryList_1402EA340& tOther);
};

// Copy assignment: reuses the storage when it is large enough, and otherwise replaces it with one of the exact size.
// 0x00000001402EA340
EntryList_1402EA340& EntryList_1402EA340::operator=(const EntryList_1402EA340& tOther)
{
    if (this != &tOther)
    {
        if (tOther.nSize <= nSize)
        {
            Entry_1402EA340* pEnd = CopyRange(tOther.pData, tOther.pData + tOther.nSize, pData);
            DestroyRange(pEnd, pData + nSize);
            nSize = tOther.nSize;
        }
        else if (tOther.nSize <= nCapacity)
        {
            Entry_1402EA340* pEnd = CopyRange(tOther.pData, tOther.pData + nSize, pData);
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
            Entry_1402EA340* pNew = AllocateItems<Entry_1402EA340>(tOther.nSize);
            ConstructRange(tOther.pData, tOther.pData + tOther.nSize, pNew);
            nSize = tOther.nSize;
            nCapacity = tOther.nSize;
            bNotOwned = 0;
            pData = pNew;
        }
    }
    return *this;
}
