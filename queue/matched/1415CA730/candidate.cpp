// The compiler's atexit destructor of a global buffer: frees the owned memory unless its capacity is marked not owned.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
extern unsigned long long g_0000000141E57778;   // 0x0000000141E57778
extern char g_0000000141E57768[];   // 0x0000000141E57768
// iblis: differs the other unit declares the buffer object as raw bytes; here its data pointer and capacity are read as fields

// 0x00000001415CA730
void sub_00000001415CA730()
{
    if (g_0000000141E57778 & 0x8000000000000000ull)
        return;
    void* pMemory = (*(void**)g_0000000141E57768);
    sub_0000000140BB4BD0()->Free(pMemory);
}
