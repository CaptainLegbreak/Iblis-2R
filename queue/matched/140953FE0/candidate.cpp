// Drops the shared string buffer of each 32-byte entry in [pBegin, pEnd); the last reference frees the buffer.
extern "C" long _InterlockedDecrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedDecrement)

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct SharedBuffer_140953FE0
{
    long volatile nRefs;   // 0x00
};

struct Entry_140953FE0
{
    SharedBuffer_140953FE0* pBuffer;   // 0x00
    char pad8[0x18];
};

// 0x0000000140953FE0
void sub_0000000140953FE0(Entry_140953FE0* pBegin, Entry_140953FE0* pEnd)
{
    for (; pBegin != pEnd; ++pBegin)
    {
        SharedBuffer_140953FE0* pBuffer = pBegin->pBuffer;
        if (_InterlockedDecrement(&pBuffer->nRefs) <= 0)
            sub_0000000140BB4BD0()->Free(pBuffer);
    }
}
