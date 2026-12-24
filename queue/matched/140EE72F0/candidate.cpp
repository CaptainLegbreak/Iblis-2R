typedef void (*PFN_sub_00000001414F81D0)(void*, void*, void*, void*);
extern PFN_sub_00000001414F81D0 g_000000014154E860;   // 0x000000014154E860

// 0x0000000140EE72F0
void sub_0000000140EE72F0(char* pThis, void* p2, void* p3, void* p4)
{
    g_000000014154E860(pThis + 72, p2, p3, p4);
}
