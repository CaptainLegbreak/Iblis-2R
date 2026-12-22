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

struct Entry_1408E74E0
{
    char ab00[0x1928];                          // 0x00

    Entry_1408E74E0(Entry_1408E74E0&& tOther);   // 0x00000001408F3E20
    ~Entry_1408E74E0();   // 0x00000001408DF620
};

// The element's copy constructor.
Entry_1408E74E0* sub_00000001408F39E0(Entry_1408E74E0* pTo, const Entry_1408E74E0& tFrom);   // 0x00000001408F39E0

struct Vector_1408E74E0
{
    Entry_1408E74E0* pData;                         // 0x00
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
            Entry_1408E74E0* pNew = (Entry_1408E74E0*)sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Entry_1408E74E0), 0x10);
            Entry_1408E74E0* pOut = pNew;
            Entry_1408E74E0* pEnd = pData + nSize;
            for (Entry_1408E74E0* p = pData; p != pEnd; ++pOut, ++p)
                new (pOut) Entry_1408E74E0(static_cast<Entry_1408E74E0&&>(*p));
            pEnd = pData + nSize;
            for (Entry_1408E74E0* p = pData; p != pEnd; ++p)
                p->~Entry_1408E74E0();
            if (!bNotOwned)
            {
                void* pMemory = pData;
                sub_0000000140BB4BD0()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    void PushBack(const Entry_1408E74E0& tValue);
};

// Appends an element, which may be one of the vector's own.
// 0x00000001408E74E0
void Vector_1408E74E0::PushBack(const Entry_1408E74E0& tValue)
{
    unsigned long long nIndex = &tValue - pData;
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Entry_1408E74E0* pTo = pData + nSize;
    if (nIndex < nSize)
        sub_00000001408F39E0(pTo, pData[nIndex]);
    else
        sub_00000001408F39E0(pTo, tValue);
    ++nSize;
}
