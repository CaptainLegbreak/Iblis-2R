struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct Map_14011ACC0;
extern Map_14011ACC0 g_0000000141E99D60;   // 0x0000000141E99D60
extern void* g_0000000141E99D80;   // 0x0000000141E99D80
extern long long g_0000000141E99D90;   // 0x0000000141E99D90
struct Map_14011ACC0;
void sub_000000014011ACC0(Map_14011ACC0* pMap);   // 0x000000014011ACC0

// Exit-time teardown of a global: frees its owned text buffer, then destroys the rest.
// 0x00000001415214A0
void sub_00000001415214A0()
{
    if (g_0000000141E99D90 >= 0)
    {
        void* pData = g_0000000141E99D80;
        sub_0000000140B3AC60()->Free(pData);
    }
    sub_000000014011ACC0(&g_0000000141E99D60);
}
