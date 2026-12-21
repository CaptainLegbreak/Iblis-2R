// iblis: std:c++17
// Grows a vector of 0x258-byte records to hold at least nCount: new capacity max(nCount, capacity * 3 / 2), records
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

struct Record_1407B8F80
{
    char aData[0x258];

    Record_1407B8F80(const Record_1407B8F80& tOther);   // 0x00000001407B8F80
};

struct Object_140C023D0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy(unsigned int nFlags);
};

struct Vector_140C023D0
{
    Record_1407B8F80* pData;                // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bFixed : 1;          //      set: pData is storage the vector does not own

    void Reserve(unsigned long long nCount);
};

// 0x0000000140C023D0
void Vector_140C023D0::Reserve(unsigned long long nCount)
{
    if (nCount > nCapacity)
    {
        unsigned long long nNew = nCapacity + nCapacity / 2;
        if (nNew < nCount)
            nNew = nCount;
        nCapacity = nNew;
        Record_1407B8F80* pNew = (Record_1407B8F80*)sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Record_1407B8F80), 8);
        Record_1407B8F80* pOut = pNew;
        Record_1407B8F80* pEnd = pData + nSize;
        for (Record_1407B8F80* p = pData; p != pEnd; ++pOut, ++p)
            new (pOut) Record_1407B8F80(*p);
        pEnd = pData + nSize;
        for (Record_1407B8F80* p = pData; p != pEnd; ++p)
            reinterpret_cast<Object_140C023D0*>(p)->Destroy(0);
        if (!bFixed)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
        pData = pNew;
        bFixed = 0;
    }
}
