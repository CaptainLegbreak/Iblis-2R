extern "C" long _InterlockedExchange(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchange)

extern int g_0000000141E08B14;   // 0x0000000141E08B14
extern int g_0000000141CF2414;   // 0x0000000141CF2414
extern int g_0000000141E09D8C;   // 0x0000000141E09D8C
extern long volatile g_0000000141D3AE18;   // 0x0000000141D3AE18

struct State_140759B70;
State_140759B70* sub_0000000140759B70();   // 0x0000000140759B70
void sub_0000000140759E70(void* pObject, int nValue);   // 0x0000000140759E70
bool sub_0000000140753B40();   // 0x0000000140753B40

// 0x0000000140753A90
int sub_0000000140753A90()
{
    g_0000000141E08B14 = 1;
    sub_0000000140759E70(((void*)sub_0000000140759B70()), g_0000000141CF2414);
    if (!sub_0000000140753B40())
    {
        g_0000000141E09D8C = 2;
        return 0;
    }
    _InterlockedExchange(&g_0000000141D3AE18, 1);
    return 0;
}
