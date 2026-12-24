typedef void (*PFN_sub_00000001414B9E40)(void*, void*, void*, void*);
extern long long g_000000014154E9F8;   // 0x000000014154E9F8

// 0x00000001414B9E40
void sub_00000001414B9E40(char* pThis, void* p2, void* p3, void* p4)
{
    (*(PFN_sub_00000001414B9E40*)&g_000000014154E9F8)(pThis + 8, p2, p3, p4);
}
