// iblis: std:c++17
#include <atomic>
#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Array_140094DB0
{
    void* pData;                            // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    Array_140094DB0() : pData(nullptr), nCount(0), nCapacity(0), bNotOwned(0) {}
    Array_140094DB0(Array_140094DB0&& tOther) : Array_140094DB0() { Assign(&tOther); }
    void Assign(Array_140094DB0* pOther);   // 0x0000000140095B60
};

struct String_140094DB0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char szLocal[0x10];                     // 0x18

    String_140094DB0(String_140094DB0&& tOther);   // 0x000000014005D060
};

struct Entry_140094DB0
{
    Array_140094DB0 t00;                            // 0x00
    String_140094DB0 t18;                           // 0x18

    Entry_140094DB0(Entry_140094DB0&& o) : t00(static_cast<Array_140094DB0&&>(o.t00)), t18(static_cast<String_140094DB0&&>(o.t18)) {}
    ~Entry_140094DB0();   // 0x00000001400940E0
};

struct Vector_140094DB0
{
    Entry_140094DB0* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline void Reserve(unsigned long long nRequired)
    {
        if (nRequired > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nRequired)
                nNew = nRequired;
            nCapacity = nNew;
            Entry_140094DB0* pNew = (Entry_140094DB0*)sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Entry_140094DB0), 0x10);
            Entry_140094DB0* pOut = pNew;
            Entry_140094DB0* pEnd = pData + nSize;
            for (Entry_140094DB0* p = pData; p != pEnd; ++pOut, ++p)
                new (pOut) Entry_140094DB0(static_cast<Entry_140094DB0&&>(*p));
            pEnd = pData + nSize;
            for (Entry_140094DB0* p = pData; p != pEnd; ++p)
                p->~Entry_140094DB0();
            if (!bNotOwned)
            {
                void* pMemory = pData;
                sub_0000000140BB4BD0()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    void PushBack(Entry_140094DB0&& tValue);
};

// Appends an element, which may be one of the vector's own.
// 0x0000000140094DB0
void Vector_140094DB0::PushBack(Entry_140094DB0&& tValue)
{
    unsigned long long nIndex = &tValue - pData;
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Entry_140094DB0* pTo = pData + nSize;
    if (nIndex < nSize)
        new (pTo) Entry_140094DB0(static_cast<Entry_140094DB0&&>(pData[nIndex]));
    else
        new (pTo) Entry_140094DB0(static_cast<Entry_140094DB0&&>(tValue));
    ++nSize;
}
