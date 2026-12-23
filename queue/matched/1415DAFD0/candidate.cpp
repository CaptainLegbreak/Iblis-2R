// At exit: destroys the global object at 0x0000000141D274B8: its own vtable, then its inline string member
// (heap data freed through the default allocator), then the base vtable.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

extern void* g_00000001417FB418[];   // 0x00000001417FB418
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
extern const void* g_0000000141D274B8;    // 0x0000000141D274B8
extern char* g_0000000141D274C0;          // 0x0000000141D274C0
extern long long g_0000000141D274D0;      // 0x0000000141D274D0

// 0x00000001415DAFD0
void sub_00000001415DAFD0()
{
    g_0000000141D274B8 = (const char*)g_00000001417FB418;
    if (g_0000000141D274D0 >= 0)
    {
        char* pData = g_0000000141D274C0;
        sub_0000000140BB4BD0()->Free(pData);
    }
    g_0000000141D274B8 = g_000000014176C5F0;
}
