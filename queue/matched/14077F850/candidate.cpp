typedef void (*PFN_sub_000000014077F850)(void*, void*, void*, void*);
extern PFN_sub_000000014077F850 g_000000014154E7D0;   // 0x000000014154E7D0

// 0x000000014077F850
void sub_000000014077F850(void** p1, void* p2, void* p3, void* p4)
{
    g_000000014154E7D0(*p1, p2, p3, p4);
}
