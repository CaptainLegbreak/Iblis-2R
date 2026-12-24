// Accessor shape read from the disassembly.

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct String_1400357E0;
extern String_1400357E0 g_0000000141DCE7C8;   // 0x0000000141DCE7C8
extern unsigned long long g_0000000141DCE7D8;   // 0x0000000141DCE7D8

// 0x000000014154CD60
void sub_000000014154CD60()
{
    if (!(g_0000000141DCE7D8 & 0x8000000000000000ull))
    {
        void* pMemory = *(void**)&g_0000000141DCE7C8;   // the string's data pointer
        sub_0000000140B3AC60()->Free(pMemory);
    }
}
