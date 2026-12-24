// At exit: clears the count at 0x0000000141D616D4, runs the cleanup at sub_0000000140B4D8E0 on the object at
// 0x0000000141D61640, frees its buffer through the object's allocator, and clears the buffer and its count.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct sub_0000000140B4D810_Object;
void sub_0000000140B4D8E0(sub_0000000140B4D810_Object* pObject);   // 0x0000000140B4D8E0
// first member: its allocator
extern sub_0000000140B4D810_Object g_0000000141D61640;   // 0x0000000141D61640
extern void* g_0000000141D616B8;   // 0x0000000141D616B8
extern int g_0000000141D616C4;     // 0x0000000141D616C4
extern int g_0000000141D616D4;     // 0x0000000141D616D4

// 0x000000014152E3F0
void sub_000000014152E3F0()
{
    g_0000000141D616D4 = 0;
    sub_0000000140B4D8E0(&g_0000000141D61640);
    if (g_0000000141D616B8)
    {
        (*reinterpret_cast<IAllocator_415AEB00**>(&g_0000000141D61640))->Free(g_0000000141D616B8);
        g_0000000141D616B8 = 0;
    }
    g_0000000141D616C4 = 0;
}
