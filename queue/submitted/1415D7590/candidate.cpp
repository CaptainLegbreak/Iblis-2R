struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
extern bool g_0000000141EAB248;   // 0x0000000141EAB248
extern long long g_0000000141EAB230;   // 0x0000000141EAB230
extern void* g_0000000141EAB220;   // 0x0000000141EAB220

// 0x00000001415D7590
void sub_00000001415D7590()
{
    if (g_0000000141EAB248 && g_0000000141EAB230 >= 0)
    {
        void* pMemory = g_0000000141EAB220;
        sub_0000000140BB4BD0()->Free(pMemory);
    }
    g_0000000141EAB248 = false;
}
