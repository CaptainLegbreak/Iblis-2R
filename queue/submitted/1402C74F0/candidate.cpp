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

struct Buffer_1402C74F0
{
    bool bFlag0;                            // 0x00
    bool bFlag1;                            // 0x01
    int nUnk04;                             // 0x04
    void* pData;                            // 0x08
    unsigned long long nCount;              // 0x10
    unsigned long long nCapacity;           // 0x18
    unsigned long long aInline[6];          // 0x20

    Buffer_1402C74F0();   // 0x00000001402C81A0
};
struct Slot_1402C74F0
{
    Buffer_1402C74F0 tBuffer;                       // 0x00
};
struct Record
{
    unsigned long long n000 = 0;            // 0x000
    unsigned long long n008 = 0;            // 0x008
    unsigned long long n010 = 1;            // 0x010
    unsigned long long n018 = 0;            // 0x018
    unsigned long long n020 = 0;            // 0x020
    Slot_1402C74F0 at028[3] = {};                   // 0x028
    Slot_1402C74F0 at118[3] = {};                   // 0x118
    unsigned long long n208 = 0;            // 0x208
    unsigned long long n210 = 0;            // 0x210
    unsigned long long n218 = 0;            // 0x218
    unsigned long long n220 = 0;            // 0x220
    unsigned long long n228 = 0;            // 0x228
    unsigned long long n230 = 0;            // 0x230
    unsigned long long n238 = 0;            // 0x238
    unsigned long long n240 = 0;            // 0x240
    unsigned long long n248 = 0;            // 0x248
    unsigned long long n250 = 0;            // 0x250
    unsigned long long n258 = 0;            // 0x258
    unsigned long long n260 = 0;            // 0x260

    Record() = default;
    Record(Record&& tOther);   // 0x00000001402C8690
};
void sub_00000001402C7ED0(Record* pFirst, Record* pLast);   // 0x00000001402C7ED0

struct Vector_1402C74F0
{
    Record* pData;                         // 0x00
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
            Record* pNew = (Record*)sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Record), 0x10);
            Record* pOut = pNew;
            Record* pEnd = pData + nSize;
            for (Record* p = pData; p != pEnd; ++pOut, ++p)
                new (pOut) Record(static_cast<Record&&>(*p));
            sub_00000001402C7ED0(pData, pData + nSize);
            if (!bNotOwned)
            {
                void* pMemory = pData;
                sub_0000000140BB4BD0()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    Record& EmplaceBack();
};

// Appends an empty element and returns it.
// 0x00000001402C74F0
Record& Vector_1402C74F0::EmplaceBack()
{
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Record* pTo = pData + nSize;
    new (pTo) Record();
    ++nSize;
    return *pTo;
}
