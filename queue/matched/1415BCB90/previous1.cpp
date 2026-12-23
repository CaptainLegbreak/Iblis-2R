// At exit: clears the count at 0x0000000141E50984, runs the cleanup at sub_0000000140BC7C80 on the object at
// 0x0000000141E508F0, frees its buffer through the object's allocator, and clears the buffer and its count.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct sub_0000000140BC7BB0_Object;
void sub_0000000140BC7C80(sub_0000000140BC7BB0_Object* pObject);   // 0x0000000140BC7C80
// first member: its allocator
extern char g_0000000141E508F0[];   // 0x0000000141E508F0
extern void* g_0000000141E50968;   // 0x0000000141E50968
extern int g_0000000141E50974;     // 0x0000000141E50974
extern int g_0000000141E50984;     // 0x0000000141E50984

// 0x00000001415BCB90
void sub_00000001415BCB90()
{
    g_0000000141E50984 = 0;
    sub_0000000140BC7C80(reinterpret_cast<sub_0000000140BC7BB0_Object*>(g_0000000141E508F0));
    if (g_0000000141E50968)
    {
        (*reinterpret_cast<IAllocator_415AEB00**>(g_0000000141E508F0))->Free(g_0000000141E50968);
        g_0000000141E50968 = 0;
    }
    g_0000000141E50974 = 0;
}
