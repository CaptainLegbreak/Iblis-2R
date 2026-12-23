extern "C" long _InterlockedExchange(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchange)

extern int g_0000000141EF7D84;   // 0x0000000141EF7D84
extern int g_0000000141DE1624;   // 0x0000000141DE1624
extern int g_0000000141EF8FFC;   // 0x0000000141EF8FFC
extern long volatile g_0000000141E2A0C8;   // 0x0000000141E2A0C8

struct State_1407CA910;
State_1407CA910* sub_00000001407CA910();   // 0x00000001407CA910
void sub_00000001407CAC10(void* pObject, int nValue);   // 0x00000001407CAC10
bool sub_00000001407C4710();   // 0x00000001407C4710

// 0x00000001407C4660
int sub_00000001407C4660()
{
    g_0000000141EF7D84 = 1;
    sub_00000001407CAC10(((void*)sub_00000001407CA910()), g_0000000141DE1624);
    if (!sub_00000001407C4710())
    {
        g_0000000141EF8FFC = 2;
        return 0;
    }
    _InterlockedExchange(&g_0000000141E2A0C8, 1);
    return 0;
}
