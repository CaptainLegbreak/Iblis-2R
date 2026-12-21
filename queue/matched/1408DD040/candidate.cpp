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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Record_1408BFAD0
{
    char aData[0x88];

    Record_1408BFAD0(const Record_1408BFAD0& tOther);   // 0x00000001408BFAD0
};

struct Object_88BA30;
Object_88BA30* sub_000000014088BA30(Object_88BA30* p, unsigned int nFlags);   // 0x000000014088BA30

struct Vector_1408DD040
{
    Record_1408BFAD0* pData;                // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bFixed : 1;          //      set: pData is storage the vector does not own

    void Reserve(unsigned long long nCount);
};

// 0x00000001408DD040
void Vector_1408DD040::Reserve(unsigned long long nCount)
{
    if (nCount > nCapacity)
    {
        unsigned long long nNew = nCapacity + nCapacity / 2;
        if (nNew < nCount)
            nNew = nCount;
        nCapacity = nNew;
        Record_1408BFAD0* pNew = (Record_1408BFAD0*)sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Record_1408BFAD0), 0x10);
        Record_1408BFAD0* pOut = pNew;
        Record_1408BFAD0* pEnd = pData + nSize;
        for (Record_1408BFAD0* p = pData; p != pEnd; ++pOut, ++p)
            new (pOut) Record_1408BFAD0(*p);
        pEnd = pData + nSize;
        for (Record_1408BFAD0* p = pData; p != pEnd; ++p)
            sub_000000014088BA30(reinterpret_cast<Object_88BA30*>(p), 0);
        if (!bFixed)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
        pData = pNew;
        bFixed = 0;
    }
}
