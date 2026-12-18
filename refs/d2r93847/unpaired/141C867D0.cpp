struct D2LogLockStrc;

void sub_0000000140078D20_DeleteLock(D2LogLockStrc* pLock);   // 0x0000000140078D20

extern D2LogLockStrc g_000000014246E968;   // 0x000000014246E968
extern void* g_0000000141CB90B0;   // 0x0000000141CB90B0
extern void* g_000000014246E940;   // 0x000000014246E940

// Compiler-made atexit destructor of a global object, written as a plain function.
// 0x0000000141C867D0
void sub_0000000141C867D0()
{
    sub_0000000140078D20_DeleteLock(&g_000000014246E968);
    g_000000014246E940 = &g_0000000141CB90B0;
}
