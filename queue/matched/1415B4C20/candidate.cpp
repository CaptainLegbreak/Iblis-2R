// The compiler's atexit destructor of a global shared block: drops one reference and frees the block on the last one.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

extern "C" long _InterlockedDecrement(volatile long* pAddend);
#pragma intrinsic(_InterlockedDecrement)

struct sub_0000000140036060_StringData;
extern sub_0000000140036060_StringData* g_0000000141E169F0;   // 0x0000000141E169F0

// 0x00000001415B4C20
void sub_00000001415B4C20()
{
    volatile long* pBlock = (volatile long*)g_0000000141E169F0;
    if (_InterlockedDecrement(pBlock) <= 0)
        sub_0000000140BB4BD0()->Free((void*)pBlock);
}
