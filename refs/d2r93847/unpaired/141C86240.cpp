struct D2LogLockStrc;

void sub_0000000140078D20_DeleteLock(D2LogLockStrc* pLock);   // 0x0000000140078D20

extern D2LogLockStrc g_000000014246B498;   // 0x000000014246B498
extern void* g_0000000141CB90B0;   // 0x0000000141CB90B0
extern void* g_000000014246B470;   // 0x000000014246B470

// Compiler-made atexit destructor of a global object, written as a plain function.
// 0x0000000141C86240
void sub_0000000141C86240()
{
    sub_0000000140078D20_DeleteLock(&g_000000014246B498);
    g_000000014246B470 = &g_0000000141CB90B0;
}
