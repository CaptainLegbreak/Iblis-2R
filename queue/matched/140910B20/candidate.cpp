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

struct Entry_140910B20
{
    unsigned long long an00[0x180 / 8];     // 0x000

    Entry_140910B20(const Entry_140910B20& tOther);   // 0x0000000140910E10
    ~Entry_140910B20();   // 0x000000014090FD70
};

struct Vector_140910B20
{
    Entry_140910B20* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

};

extern Vector_140910B20 g_0000000141C1E0B0;   // 0x0000000141C1E0B0

// Appends an element to the global array, which may be one of its own; link-time code generation put the array in for the
// method's own pointer.
// 0x0000000140910B20
void sub_0000000140910B20(void* pUnused, const Entry_140910B20& tValue)
{
    Vector_140910B20& tVector = g_0000000141C1E0B0;
    unsigned long long nIndex = &tValue - tVector.pData;
    if (g_0000000141C1E0B0.nSize == g_0000000141C1E0B0.nCapacity)
    {
        unsigned long long nRequired = g_0000000141C1E0B0.nCapacity + 1;
        if (nRequired > g_0000000141C1E0B0.nCapacity)
        {
            unsigned long long nNew = g_0000000141C1E0B0.nCapacity + g_0000000141C1E0B0.nCapacity / 2;
            if (nNew < nRequired)
                nNew = nRequired;
            g_0000000141C1E0B0.nCapacity = nNew;
            Entry_140910B20* pNew = (Entry_140910B20*)sub_0000000140B3AC60()->Allocate(nNew * sizeof(Entry_140910B20), 0x10);
            Entry_140910B20* pOut = pNew;
            Entry_140910B20* pEnd = tVector.pData + g_0000000141C1E0B0.nSize;
            for (Entry_140910B20* p = tVector.pData; p != pEnd; ++pOut, ++p)
                new (pOut) Entry_140910B20(static_cast<Entry_140910B20&&>(*p));
            pEnd = tVector.pData + g_0000000141C1E0B0.nSize;
            for (Entry_140910B20* p = tVector.pData; p != pEnd; ++p)
                p->~Entry_140910B20();
            if (!tVector.bNotOwned)
            {
                void* pMemory = tVector.pData;
                sub_0000000140B3AC60()->Free(pMemory);
            }
            tVector.pData = pNew;
            tVector.bNotOwned = 0;
        }
    }
    Entry_140910B20* pTo = tVector.pData + g_0000000141C1E0B0.nSize;
    if (nIndex < g_0000000141C1E0B0.nSize)
        new (pTo) Entry_140910B20(static_cast<const Entry_140910B20&>(tVector.pData[nIndex]));
    else
        new (pTo) Entry_140910B20(tValue);
    ++g_0000000141C1E0B0.nSize;
}
