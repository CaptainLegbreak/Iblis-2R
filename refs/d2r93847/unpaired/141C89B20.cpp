struct D2LogLockStrc;

void sub_0000000140078D20_DeleteLock(D2LogLockStrc* pLock);   // 0x0000000140078D20

extern D2LogLockStrc g_00000001427D1798;   // 0x00000001427D1798
extern void* g_0000000141CB90B0;   // 0x0000000141CB90B0
extern void* g_00000001427D1770;   // 0x00000001427D1770

// Compiler-made atexit destructor of a global object, written as a plain function.
// 0x0000000141C89B20
void sub_0000000141C89B20()
{
    sub_0000000140078D20_DeleteLock(&g_00000001427D1798);
    g_00000001427D1770 = &g_0000000141CB90B0;
}
