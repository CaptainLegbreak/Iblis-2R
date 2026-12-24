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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Array_14066C4F0
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    Array_14066C4F0() : pData(nullptr), nSize(0), nCapacity(0), bNotOwned(0) {}
    Array_14066C4F0(Array_14066C4F0&& tOther) : Array_14066C4F0() { Assign(&tOther); }
    void Assign(Array_14066C4F0* pOther);   // 0x0000000140208280
};

// The game's shared pointer.
struct Shared_14066C4F0
{
    void* pObject;                          // 0x00
    void*               pRep;               // 0x08

    Shared_14066C4F0() : pObject(nullptr), pRep(nullptr) {}
    Shared_14066C4F0(Shared_14066C4F0&& o) : pObject(o.pObject), pRep(o.pRep)
    {
        o.pObject = nullptr;
        o.pRep = nullptr;
    }
};

struct Entry_14066C4F0
{
    Array_14066C4F0 t00;                            // 0x00
    Shared_14066C4F0 t18;                           // 0x18

    Entry_14066C4F0() = default;
    Entry_14066C4F0(Entry_14066C4F0&& o) : t00(static_cast<Array_14066C4F0&&>(o.t00)), t18(static_cast<Shared_14066C4F0&&>(o.t18)) {}
    ~Entry_14066C4F0();   // 0x000000014066B9A0
};

struct Vector_14066C4F0
{
    Entry_14066C4F0* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

};

extern Vector_14066C4F0 g_0000000141ACCF70;   // 0x0000000141ACCF70

// Appends an empty element to the global array and returns it.
// 0x000000014066C4F0
Entry_14066C4F0& sub_000000014066C4F0()
{
    Vector_14066C4F0& tVector = g_0000000141ACCF70;
    if (tVector.nSize == tVector.nCapacity)
    {
        unsigned long long nRequired = tVector.nCapacity + 1;
        if (nRequired > tVector.nCapacity)
        {
            unsigned long long nNew = tVector.nCapacity + tVector.nCapacity / 2;
            if (nNew < nRequired)
                nNew = nRequired;
            tVector.nCapacity = nNew;
            Entry_14066C4F0* pNew = (Entry_14066C4F0*)sub_0000000140B3AC60()->Allocate(nNew * sizeof(Entry_14066C4F0), 0x10);
            Entry_14066C4F0* pOut = pNew;
            Entry_14066C4F0* pEnd = tVector.pData + tVector.nSize;
            for (Entry_14066C4F0* p = tVector.pData; p != pEnd; ++pOut, ++p)
                new (pOut) Entry_14066C4F0(static_cast<Entry_14066C4F0&&>(*p));
            pEnd = tVector.pData + tVector.nSize;
            for (Entry_14066C4F0* p = tVector.pData; p != pEnd; ++p)
                p->~Entry_14066C4F0();
            if (!tVector.bNotOwned)
            {
                void* pMemory = tVector.pData;
                sub_0000000140B3AC60()->Free(pMemory);
            }
            tVector.pData = pNew;
            tVector.bNotOwned = 0;
        }
    }
    Entry_14066C4F0* pTo = tVector.pData + tVector.nSize;
    new (pTo) Entry_14066C4F0();
    ++tVector.nSize;
    return *pTo;
}
