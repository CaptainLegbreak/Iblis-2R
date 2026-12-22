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

struct Entry_1409836C0
{
    unsigned long long an00[0x180 / 8];     // 0x000

    Entry_1409836C0(const Entry_1409836C0& tOther);   // 0x00000001409839B0
    ~Entry_1409836C0();   // 0x0000000140982910
};

struct Vector_1409836C0
{
    Entry_1409836C0* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

};

extern Vector_1409836C0 g_0000000141D0D280;   // 0x0000000141D0D280

// Appends an element to the global array, which may be one of its own; link-time code generation put the array in for the
// method's own pointer.
// 0x00000001409836C0
void sub_00000001409836C0(void* pUnused, const Entry_1409836C0& tValue)
{
    Vector_1409836C0& tVector = g_0000000141D0D280;
    unsigned long long nIndex = &tValue - tVector.pData;
    if (g_0000000141D0D280.nSize == g_0000000141D0D280.nCapacity)
    {
        unsigned long long nRequired = g_0000000141D0D280.nCapacity + 1;
        if (nRequired > g_0000000141D0D280.nCapacity)
        {
            unsigned long long nNew = g_0000000141D0D280.nCapacity + g_0000000141D0D280.nCapacity / 2;
            if (nNew < nRequired)
                nNew = nRequired;
            g_0000000141D0D280.nCapacity = nNew;
            Entry_1409836C0* pNew = (Entry_1409836C0*)sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Entry_1409836C0), 0x10);
            Entry_1409836C0* pOut = pNew;
            Entry_1409836C0* pEnd = tVector.pData + g_0000000141D0D280.nSize;
            for (Entry_1409836C0* p = tVector.pData; p != pEnd; ++pOut, ++p)
                new (pOut) Entry_1409836C0(static_cast<Entry_1409836C0&&>(*p));
            pEnd = tVector.pData + g_0000000141D0D280.nSize;
            for (Entry_1409836C0* p = tVector.pData; p != pEnd; ++p)
                p->~Entry_1409836C0();
            if (!tVector.bNotOwned)
            {
                void* pMemory = tVector.pData;
                sub_0000000140BB4BD0()->Free(pMemory);
            }
            tVector.pData = pNew;
            tVector.bNotOwned = 0;
        }
    }
    Entry_1409836C0* pTo = tVector.pData + g_0000000141D0D280.nSize;
    if (nIndex < g_0000000141D0D280.nSize)
        new (pTo) Entry_1409836C0(static_cast<const Entry_1409836C0&>(tVector.pData[nIndex]));
    else
        new (pTo) Entry_1409836C0(tValue);
    ++g_0000000141D0D280.nSize;
}
