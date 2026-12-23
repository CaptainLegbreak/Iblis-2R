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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct sub_0000000140036E70_StringData;
extern sub_0000000140036E70_StringData* g_0000000141E16948;   // 0x0000000141E16948

// 0x00000001415B52E0
void sub_00000001415B52E0()
{
    long* pBlock = (long*)g_0000000141E16948;
    if (_InterlockedDecrement(pBlock) <= 0)
    {
        sub_0000000140BB4BD0()->Free(pBlock);
    }
}
