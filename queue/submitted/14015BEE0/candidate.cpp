extern bool g_0000000141EDADBE;   // 0x0000000141EDADBE
extern bool g_0000000141EDADBF;   // 0x0000000141EDADBF
extern unsigned g_0000000141EDADC8;   // 0x0000000141EDADC8
struct Callback_140528150
{
    int nId;                                // 0x00
    bool (*pfnCallback)();                  // 0x08
};
extern Callback_140528150 g_00000001419E8998[2];   // 0x00000001419E8998
extern Callback_140528150 g_00000001419E77F0[4];   // 0x00000001419E77F0
extern Callback_140528150 g_0000000141A44E40[4];   // 0x0000000141A44E40
extern Callback_140528150 g_0000000141A44E80[13];   // 0x0000000141A44E80
void sub_0000000140089B40(int nId, bool (*pfnCallback)());   // 0x0000000140089B40
void sub_0000000140089CE0(int nId, bool (*pfnCallback)());   // 0x0000000140089CE0
void sub_0000000140655FD0();   // 0x0000000140655FD0
void sub_0000000140528150();   // 0x0000000140528150
void sub_0000000140159010();   // 0x0000000140159010
void sub_0000000140089DC0(const void* pTable, int nCount, int nFlags);   // 0x0000000140089DC0
bool sub_000000014015C0B0(unsigned action, unsigned mode);   // 0x000000014015C0B0
struct Action_140159E50
{
    char unk0x00[0x12];
    bool pressed;                            // 0x12
    char unk0x13[0x18 - 0x13];
};
extern Action_140159E50 g_00000001419912E0[0x45];   // 0x00000001419912E0
// iblis: differs the same 0x18-byte entries; this unit only writes the flag at +0x12, which 0x140155510 calls pressed

template <unsigned long long N>
__forceinline void Register(const Callback_140528150 (&aCallbacks)[N])
{
    const Callback_140528150* pCallback = aCallbacks;
    unsigned long long nLeft = N;
    while (nLeft--)
    {
        sub_0000000140089B40(pCallback->nId, pCallback->pfnCallback);
        ++pCallback;
    }
    sub_0000000140655FD0();
    sub_0000000140528150();
    sub_0000000140089DC0(g_0000000141A44E80, 13, 2);
    sub_0000000140089DC0(g_0000000141A44E40, 4, 2);
}
template <unsigned long long N>
__forceinline void Unregister(const Callback_140528150 (&aCallbacks)[N])
{
    const Callback_140528150* pCallback = aCallbacks;
    unsigned long long nLeft = N;
    while (nLeft--)
    {
        sub_0000000140089CE0(pCallback->nId, pCallback->pfnCallback);
        ++pCallback;
    }
}

// 0x000000014015BEE0
void sub_000000014015BEE0(unsigned int nMode, bool bShared)
{
    g_0000000141EDADC8 = nMode;
    if (nMode)
    {
        if (!g_0000000141EDADBF)
        {
            g_0000000141EDADBF = true;
            if (bShared && g_0000000141EDADBE)
            {
                Unregister(g_00000001419E8998);
                g_0000000141EDADBE = false;
            }
            Register(g_00000001419E77F0);
        }
    }
    else if (g_0000000141EDADBF)
    {
        g_0000000141EDADBF = false;
        Unregister(g_00000001419E77F0);
        if (bShared && !g_0000000141EDADBE)
        {
            Register(g_00000001419E8998);
            g_0000000141EDADBE = true;
        }
    }
    if (nMode != 1)
        sub_0000000140159010();
    for (unsigned int i = 0; i < 0x45; ++i)
        g_00000001419912E0[i].pressed = sub_000000014015C0B0(i, 1) || sub_000000014015C0B0(i, 0);
}
