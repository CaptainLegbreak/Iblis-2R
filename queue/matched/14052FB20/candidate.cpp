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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Record_140528F40
{
    char aData[0xE8];

    Record_140528F40(const Record_140528F40& tOther);   // 0x0000000140528F40
};

struct Object_1404D99C0;
Object_1404D99C0* sub_00000001404D99C0(Object_1404D99C0* pThis);   // 0x00000001404D99C0

struct Vector_14052FB20
{
    Record_140528F40* pData;                // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bFixed : 1;          //      set: pData is storage the vector does not own

    void Reserve(unsigned long long nCount);
};

// 0x000000014052FB20
void Vector_14052FB20::Reserve(unsigned long long nCount)
{
    if (nCount > nCapacity)
    {
        unsigned long long nNew = nCapacity + nCapacity / 2;
        if (nNew < nCount)
            nNew = nCount;
        nCapacity = nNew;
        Record_140528F40* pNew = (Record_140528F40*)sub_0000000140B3AC60()->Allocate(nNew * sizeof(Record_140528F40), 0x10);
        Record_140528F40* pOut = pNew;
        Record_140528F40* pEnd = pData + nSize;
        for (Record_140528F40* p = pData; p != pEnd; ++pOut, ++p)
            new (pOut) Record_140528F40(*p);
        pEnd = pData + nSize;
        for (Record_140528F40* p = pData; p != pEnd; ++p)
            sub_00000001404D99C0(reinterpret_cast<Object_1404D99C0*>(p));
        if (!bFixed)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
        pData = pNew;
        bFixed = 0;
    }
}
