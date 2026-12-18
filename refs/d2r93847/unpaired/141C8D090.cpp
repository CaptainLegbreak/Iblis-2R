struct D2LogLockStrc;

void sub_0000000140078D20_DeleteLock(D2LogLockStrc* pLock);   // 0x0000000140078D20

extern D2LogLockStrc g_00000001427FF0C0;   // 0x00000001427FF0C0
extern void* g_0000000141CB90B0;   // 0x0000000141CB90B0
extern void* g_00000001427FF098;   // 0x00000001427FF098

// Compiler-made atexit destructor of a global object, written as a plain function.
// 0x0000000141C8D090
void sub_0000000141C8D090()
{
    sub_0000000140078D20_DeleteLock(&g_00000001427FF0C0);
    g_00000001427FF098 = &g_0000000141CB90B0;
}
