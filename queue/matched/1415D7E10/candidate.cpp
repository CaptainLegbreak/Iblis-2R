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
extern unsigned long long g_00000001426215B0;   // 0x00000001426215B0
extern void* g_00000001426215A0;   // 0x00000001426215A0

// 0x00000001415D7E10
void sub_00000001415D7E10()
{
    struct Guard
    {
        ~Guard()
        {
            if (!(g_00000001426215B0 & 0x8000000000000000ull))
            {
                void* pData = g_00000001426215A0;
                sub_0000000140BB4BD0()->Free(pData);
            }
        }
    } tGuard;
}
