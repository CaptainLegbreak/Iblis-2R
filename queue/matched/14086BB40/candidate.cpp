// iblis: std:c++17
// Grows a vector of 0x88-byte records to hold at least nCount: new capacity max(nCount, capacity * 3 / 2), records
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

struct Record_14084E5D0
{
    char aData[0x88];

    Record_14084E5D0(const Record_14084E5D0& tOther);   // 0x000000014084E5D0
};

struct Object_88BA30;
Object_88BA30* sub_000000014081A630(Object_88BA30* p, unsigned int nFlags);   // 0x000000014081A630

struct Vector_14086BB40
{
    Record_14084E5D0* pData;                // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bFixed : 1;          //      set: pData is storage the vector does not own

    void Reserve(unsigned long long nCount);
};

// 0x000000014086BB40
void Vector_14086BB40::Reserve(unsigned long long nCount)
{
    if (nCount > nCapacity)
    {
        unsigned long long nNew = nCapacity + nCapacity / 2;
        if (nNew < nCount)
            nNew = nCount;
        nCapacity = nNew;
        Record_14084E5D0* pNew = (Record_14084E5D0*)sub_0000000140B3AC60()->Allocate(nNew * sizeof(Record_14084E5D0), 0x10);
        Record_14084E5D0* pOut = pNew;
        Record_14084E5D0* pEnd = pData + nSize;
        for (Record_14084E5D0* p = pData; p != pEnd; ++pOut, ++p)
            new (pOut) Record_14084E5D0(*p);
        pEnd = pData + nSize;
        for (Record_14084E5D0* p = pData; p != pEnd; ++p)
            sub_000000014081A630(reinterpret_cast<Object_88BA30*>(p), 0);
        if (!bFixed)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
        pData = pNew;
        bFixed = 0;
    }
}
