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

struct Array_1406DC120
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    Array_1406DC120() : pData(nullptr), nSize(0), nCapacity(0), bNotOwned(0) {}
    Array_1406DC120(Array_1406DC120&& tOther) : Array_1406DC120() { Assign(&tOther); }
    void Assign(Array_1406DC120* pOther);   // 0x000000014024D5D0
};

// The game's shared pointer.
struct Shared_1406DC120
{
    void* pObject;                          // 0x00
    void*               pRep;               // 0x08

    Shared_1406DC120() : pObject(nullptr), pRep(nullptr) {}
    Shared_1406DC120(Shared_1406DC120&& o) : pObject(o.pObject), pRep(o.pRep)
    {
        o.pObject = nullptr;
        o.pRep = nullptr;
    }
};

struct Entry_1406DC120
{
    Array_1406DC120 t00;                            // 0x00
    Shared_1406DC120 t18;                           // 0x18

    Entry_1406DC120() = default;
    Entry_1406DC120(Entry_1406DC120&& o) : t00(static_cast<Array_1406DC120&&>(o.t00)), t18(static_cast<Shared_1406DC120&&>(o.t18)) {}
    ~Entry_1406DC120();   // 0x00000001406DB5D0
};

struct Vector_1406DC120
{
    Entry_1406DC120* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

};

extern Vector_1406DC120 g_0000000141BBC180;   // 0x0000000141BBC180

// Appends an empty element to the global array and returns it.
// 0x00000001406DC120
Entry_1406DC120& sub_00000001406DC120()
{
    Vector_1406DC120& tVector = g_0000000141BBC180;
    if (tVector.nSize == tVector.nCapacity)
    {
        unsigned long long nRequired = tVector.nCapacity + 1;
        if (nRequired > tVector.nCapacity)
        {
            unsigned long long nNew = tVector.nCapacity + tVector.nCapacity / 2;
            if (nNew < nRequired)
                nNew = nRequired;
            tVector.nCapacity = nNew;
            Entry_1406DC120* pNew = (Entry_1406DC120*)sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Entry_1406DC120), 0x10);
            Entry_1406DC120* pOut = pNew;
            Entry_1406DC120* pEnd = tVector.pData + tVector.nSize;
            for (Entry_1406DC120* p = tVector.pData; p != pEnd; ++pOut, ++p)
                new (pOut) Entry_1406DC120(static_cast<Entry_1406DC120&&>(*p));
            pEnd = tVector.pData + tVector.nSize;
            for (Entry_1406DC120* p = tVector.pData; p != pEnd; ++p)
                p->~Entry_1406DC120();
            if (!tVector.bNotOwned)
            {
                void* pMemory = tVector.pData;
                sub_0000000140BB4BD0()->Free(pMemory);
            }
            tVector.pData = pNew;
            tVector.bNotOwned = 0;
        }
    }
    Entry_1406DC120* pTo = tVector.pData + tVector.nSize;
    new (pTo) Entry_1406DC120();
    ++tVector.nSize;
    return *pTo;
}
