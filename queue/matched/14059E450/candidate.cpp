// iblis: std:c++17
// Grows a vector of 0xE8-byte records to hold at least nCount: new capacity max(nCount, capacity * 3 / 2), records
// copy-constructed into a block from the process allocator, the old ones destroyed and their block freed when the
// vector owned it.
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

struct Record_140597870
{
    char aData[0xE8];

    Record_140597870(const Record_140597870& tOther);   // 0x0000000140597870
};

struct Object_140548210;
Object_140548210* sub_0000000140548210(Object_140548210* pThis);   // 0x0000000140548210

struct Vector_14059E450
{
    Record_140597870* pData;                // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bFixed : 1;          //      set: pData is storage the vector does not own

    void Reserve(unsigned long long nCount);
};

// 0x000000014059E450
void Vector_14059E450::Reserve(unsigned long long nCount)
{
    if (nCount > nCapacity)
    {
        unsigned long long nNew = nCapacity + nCapacity / 2;
        if (nNew < nCount)
            nNew = nCount;
        nCapacity = nNew;
        Record_140597870* pNew = (Record_140597870*)sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Record_140597870), 0x10);
        Record_140597870* pOut = pNew;
        Record_140597870* pEnd = pData + nSize;
        for (Record_140597870* p = pData; p != pEnd; ++pOut, ++p)
            new (pOut) Record_140597870(*p);
        pEnd = pData + nSize;
        for (Record_140597870* p = pData; p != pEnd; ++p)
            sub_0000000140548210(reinterpret_cast<Object_140548210*>(p));
        if (!bFixed)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
        pData = pNew;
        bFixed = 0;
    }
}
