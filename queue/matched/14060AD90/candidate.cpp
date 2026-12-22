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

struct String_14060AD90
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char szLocal[0x40];                     // 0x18

    String_14060AD90()
    {
        nSize = 0;
        pData = szLocal;
        nCapacity = 15;
        bNotOwned = 1;
        *pData = 0;
        nCapacity = 0x3F;
    }
    String_14060AD90(String_14060AD90&& tOther);   // 0x000000014051EDB0
};
struct Block_14060AD90
{
    float af00[16];                         // 0x00
};

struct alignas(16) Record_1405B7150
{
    int n00;                                // 0x00
    alignas(16) Block_14060AD90 t10;                // 0x10
    String_14060AD90 t50;                           // 0x50
    unsigned long long nA8;                 // 0xA8
    int nB0;                                // 0xB0
};
void sub_00000001405B7150(Record_1405B7150* pFirst, Record_1405B7150* pLast);   // 0x00000001405B7150

struct Vector_14060AD90
{
    Record_1405B7150* pData;                         // 0x00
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
            Record_1405B7150* pNew = (Record_1405B7150*)sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Record_1405B7150), 0x10);
            Record_1405B7150* pOut = pNew;
            Record_1405B7150* pEnd = pData + nSize;
            for (Record_1405B7150* p = pData; p != pEnd; ++pOut, ++p)
                new (pOut) Record_1405B7150(static_cast<Record_1405B7150&&>(*p));
            sub_00000001405B7150(pData, pData + nSize);
            if (!bNotOwned)
            {
                void* pMemory = pData;
                sub_0000000140BB4BD0()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    Record_1405B7150& EmplaceBack();
};

// Appends an empty element and returns it.
// 0x000000014060AD90
Record_1405B7150& Vector_14060AD90::EmplaceBack()
{
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Record_1405B7150* pTo = pData + nSize;
    new (pTo) Record_1405B7150();
    ++nSize;
    return *pTo;
}
