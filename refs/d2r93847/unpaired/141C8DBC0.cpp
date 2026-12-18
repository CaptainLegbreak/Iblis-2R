struct D2LogLockStrc;

void sub_0000000140078D20_DeleteLock(D2LogLockStrc* pLock);   // 0x0000000140078D20

extern D2LogLockStrc g_0000000142807D28;   // 0x0000000142807D28
extern void* g_0000000141CB90B0;   // 0x0000000141CB90B0
extern void* g_0000000142807D00;   // 0x0000000142807D00

// Compiler-made atexit destructor of a global object, written as a plain function.
// 0x0000000141C8DBC0
void sub_0000000141C8DBC0()
{
    sub_0000000140078D20_DeleteLock(&g_0000000142807D28);
    g_0000000142807D00 = &g_0000000141CB90B0;
}
