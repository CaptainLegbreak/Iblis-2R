// At exit: destroys the global object at 0x0000000141C38298: its own vtable, then its inline string member
// (heap data freed through the default allocator), then the base vtable.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

extern void* g_000000014170DFC0[];   // 0x000000014170DFC0
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8
extern const void* g_0000000141C38298;    // 0x0000000141C38298
extern char* g_0000000141C382A0;          // 0x0000000141C382A0
extern long long g_0000000141C382B0;      // 0x0000000141C382B0

// 0x000000014154C7B0
void sub_000000014154C7B0()
{
    g_0000000141C38298 = (const char*)g_000000014170DFC0;
    if (g_0000000141C382B0 >= 0)
    {
        char* pData = g_0000000141C382A0;
        sub_0000000140B3AC60()->Free(pData);
    }
    g_0000000141C38298 = g_000000014167F0C8;
}
