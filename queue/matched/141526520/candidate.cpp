// Stands for the compiler's atexit destructor (??__F) of a reference-counted global: drops the reference and frees the block when it reaches zero.
extern "C" long _InterlockedDecrement(long volatile* pValue);

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct sub_00000001400360C0_StringData;
extern sub_00000001400360C0_StringData* g_0000000141D27768;   // 0x0000000141D27768

// 0x0000000141526520
void sub_0000000141526520()
{
    long* pBlock = (long*)g_0000000141D27768;
    if (_InterlockedDecrement(pBlock) <= 0)
    {
        sub_0000000140B3AC60()->Free(pBlock);
    }
}
