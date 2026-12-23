// Written by port/gen3.py from the disassembly.

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
extern unsigned long long g_0000000141E53DD0;   // 0x0000000141E53DD0
extern char g_0000000141E53DC0[];   // 0x0000000141E53DC0
// iblis: differs the buffer's data pointer is read here; another unit only takes the object's address (char[])

// 0x00000001415BF650
void sub_00000001415BF650()
{
    if (g_0000000141E53DD0 & 0x8000000000000000ull)
        return;
    void* pMemory = (*(void**)g_0000000141E53DC0);
    sub_0000000140BB4BD0()->Free(pMemory);
}
