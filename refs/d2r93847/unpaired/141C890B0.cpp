struct D2LogLockStrc;

void sub_0000000140078D20_DeleteLock(D2LogLockStrc* pLock);   // 0x0000000140078D20

extern D2LogLockStrc g_0000000142677460;   // 0x0000000142677460
extern void* g_0000000141CB90B0;   // 0x0000000141CB90B0
extern void* g_0000000142677438;   // 0x0000000142677438

// Compiler-made atexit destructor of a global object, written as a plain function.
// 0x0000000141C890B0
void sub_0000000141C890B0()
{
    sub_0000000140078D20_DeleteLock(&g_0000000142677460);
    g_0000000142677438 = &g_0000000141CB90B0;
}
