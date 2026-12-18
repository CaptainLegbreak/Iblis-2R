// D2R-only: one-time initialisation guarded by a flag. Written from the disassembly.

extern bool g_0000000143562438;   // 0x0000000143562438
extern int g_000000014356243C;   // 0x000000014356243C

struct D2LogLockStrc;

void sub_0000000140078D20_DeleteLock(D2LogLockStrc* pLock);   // 0x0000000140078D20
void sub_000000014121C820();   // 0x000000014121C820

// 0x000000014121C7F0
void sub_000000014121C7F0(D2LogLockStrc* pLock)
{
    if (!g_0000000143562438)
    {
        sub_0000000140078D20_DeleteLock(pLock);
        ++g_000000014356243C;
        sub_000000014121C820();
        g_0000000143562438 = true;
    }
}
