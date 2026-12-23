struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct Map_1401400E0;
extern Map_1401400E0 g_0000000141F89170;   // 0x0000000141F89170
extern void* g_0000000141F89190;   // 0x0000000141F89190
extern long long g_0000000141F891A0;   // 0x0000000141F891A0
struct Map_1401400E0;
void sub_00000001401400E0(Map_1401400E0* pMap);   // 0x00000001401400E0

// Exit-time teardown of a global: frees its owned text buffer, then destroys the rest.
// 0x00000001415AFC20
void sub_00000001415AFC20()
{
    if (g_0000000141F891A0 >= 0)
    {
        void* pData = g_0000000141F89190;
        sub_0000000140BB4BD0()->Free(pData);
    }
    sub_00000001401400E0(&g_0000000141F89170);
}
