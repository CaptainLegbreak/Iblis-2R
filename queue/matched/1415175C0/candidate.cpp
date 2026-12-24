typedef void (*PFN_sub_00000001415175C0)(void*, void*, void*, void*);
extern PFN_sub_00000001415175C0 g_000000014154E578;   // 0x000000014154E578

// 0x00000001415175C0
void sub_00000001415175C0(char* pThis, void* p2, void* p3, void* p4)
{
    g_000000014154E578(pThis + 8, p2, p3, p4);
}
