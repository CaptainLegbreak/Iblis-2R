// iblis: std:c++17
// Copy constructor of an array of 40-byte protobuf messages: allocates room for the source's count and copy-constructs
// each element (cleared message, then MergeFrom).
#include <new>
#include <cstring>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

extern void* g_00000001417D2E00[];   // 0x00000001417D2E00

struct Message_00000001411C5AE0
{
    unsigned char head[8];
    unsigned char internal_metadata[8];
    unsigned int has_bits;
    unsigned char pad_14[4];
    unsigned long long f_18;
    unsigned long long f_20;
    void MergeFrom(const Message_00000001411C5AE0& from);   // 0x00000001411C5AE0

    Message_00000001411C5AE0(const Message_00000001411C5AE0& from)
    {
        *reinterpret_cast<void**>(head) = g_00000001417D2E00;
        *reinterpret_cast<void**>(internal_metadata) = 0;
        *reinterpret_cast<int*>(pad_14) = 0;
        memset(&has_bits, 0, sizeof(has_bits));
        f_18 = 0;
        f_20 = 0;
        MergeFrom(from);
    }
};

struct Array_1410F3B00
{
    Message_00000001411C5AE0* pData;        // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10 (bit 63: storage not owned)
};

// 0x00000001410F3B00
Array_1410F3B00* sub_00000001410F3B00(Array_1410F3B00* pThis, const Array_1410F3B00* pOther)
{
    pThis->pData = 0;
    pThis->nSize = 0;
    pThis->nCapacity = 0;
    const Message_00000001411C5AE0* pBegin = pOther->pData;
    const Message_00000001411C5AE0* pEnd = pBegin + pOther->nSize;
    long long nCount = pEnd - pBegin;
    Message_00000001411C5AE0* pOut = (Message_00000001411C5AE0*)sub_0000000140BB4BD0()->Allocate(nCount * sizeof(Message_00000001411C5AE0), 16);
    pThis->pData = pOut;
    pThis->nCapacity = nCount & 0x7FFFFFFFFFFFFFFF;
    for (; pBegin != pEnd; ++pBegin, ++pOut)
    {
        new (pOut) Message_00000001411C5AE0(*pBegin);
    }
    pThis->nSize = nCount;
    return pThis;
}
