// Drops the shared string buffer of each 32-byte entry in [pBegin, pEnd); the last reference frees the buffer.

#include <intrin.h>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct SharedBuffer_1408E12D0
{
    long volatile nRefs;   // 0x00
};

struct Entry_1408E12D0
{
    SharedBuffer_1408E12D0* pBuffer;   // 0x00
    char pad8[0x18];
};

// 0x00000001408E12D0
void sub_00000001408E12D0(Entry_1408E12D0* pBegin, Entry_1408E12D0* pEnd)
{
    for (; pBegin != pEnd; ++pBegin)
    {
        SharedBuffer_1408E12D0* pBuffer = pBegin->pBuffer;
        if (_InterlockedDecrement(&pBuffer->nRefs) <= 0)
            sub_0000000140B3AC60()->Free(pBuffer);
    }
}
