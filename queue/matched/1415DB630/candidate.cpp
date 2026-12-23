// Accessor shape read from the disassembly.

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct String_140035890;
extern String_140035890 g_0000000141EBDAA0;   // 0x0000000141EBDAA0
extern unsigned long long g_0000000141EBDAB0;   // 0x0000000141EBDAB0

// 0x00000001415DB630
void sub_00000001415DB630()
{
    if (!(g_0000000141EBDAB0 & 0x8000000000000000ull))
    {
        void* pMemory = *(void**)&g_0000000141EBDAA0;   // the string's data pointer
        sub_0000000140BB4BD0()->Free(pMemory);
    }
}
