// The compiler's atexit destructor of a global string: frees the owned buffer.
struct IAllocator_1415AF140
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_1415AF140* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
extern long long g_00000001419D5178;   // 0x00000001419D5178
extern void* g_00000001419D5168;   // 0x00000001419D5168

// 0x00000001415AF140
void sub_00000001415AF140()
{
    if (g_00000001419D5178 >= 0)
    {
        void* pMemory = g_00000001419D5168;
        IAllocator_1415AF140* pAllocator = sub_0000000140BB4BD0();
        pAllocator->Free(pMemory);
        return;
    }
}
