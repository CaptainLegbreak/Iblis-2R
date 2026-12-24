// The compiler's atexit destructor of a global buffer: frees the owned memory unless its capacity is marked not owned.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
extern unsigned long long g_0000000141956000;   // 0x0000000141956000
struct String_1400357E0;
extern String_1400357E0 g_0000000141955FF0;   // 0x0000000141955FF0

// 0x0000000141525F80
void sub_0000000141525F80()
{
    struct Guard
    {
        ~Guard()
        {
            if (!(g_0000000141956000 & 0x8000000000000000ull))
            {
                void* pData = (*(void**)&g_0000000141955FF0);
                sub_0000000140B3AC60()->Free(pData);
            }
        }
    } tGuard;
}
