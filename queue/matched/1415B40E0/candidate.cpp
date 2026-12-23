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
extern unsigned long long g_00000001419F50B8;   // 0x00000001419F50B8
struct String_140035890;
extern String_140035890 g_00000001419F50A8;   // 0x00000001419F50A8

// 0x00000001415B40E0
void sub_00000001415B40E0()
{
    if (g_00000001419F50B8 & 0x8000000000000000ull)
        return;
    void* pMemory = (*(void**)&g_00000001419F50A8);
    sub_0000000140BB4BD0()->Free(pMemory);
}
