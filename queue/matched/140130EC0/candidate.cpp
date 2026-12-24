extern bool g_0000000141DEBB1E;   // 0x0000000141DEBB1E
extern bool g_0000000141DEBB1F;   // 0x0000000141DEBB1F
extern unsigned g_0000000141DEBB28;   // 0x0000000141DEBB28
struct Callback_1404B9870
{
    int nId;                                // 0x00
    bool (*pfnCallback)();                  // 0x08
};
extern Callback_1404B9870 g_00000001418F9938[2];   // 0x00000001418F9938
extern Callback_1404B9870 g_00000001418F8790[4];   // 0x00000001418F8790
extern Callback_1404B9870 g_0000000141955C40[4];   // 0x0000000141955C40
extern Callback_1404B9870 g_0000000141955C80[13];   // 0x0000000141955C80
void sub_000000014007AA80(int nId, bool (*pfnCallback)());   // 0x000000014007AA80
void sub_000000014007AB40(int nId, bool (*pfnCallback)());   // 0x000000014007AB40
void sub_00000001405E66A0();   // 0x00000001405E66A0
void sub_00000001404B9870();   // 0x00000001404B9870
void sub_000000014012DFF0();   // 0x000000014012DFF0
void sub_000000014007AC20(const void* pTable, int nCount, int nFlags);   // 0x000000014007AC20
bool sub_0000000140131090(unsigned action, unsigned mode);   // 0x0000000140131090
struct Action_14012EE30
{
    char unk0x00[0x12];
    bool pressed;                            // 0x12
    char unk0x13[0x18 - 0x13];
};
extern Action_14012EE30 g_00000001418A2300[0x45];   // 0x00000001418A2300
// iblis: differs the same 0x18-byte entries; this unit only writes the flag at +0x12, which 0x14012A490 calls pressed

template <unsigned long long N>
__forceinline void Register(const Callback_1404B9870 (&aCallbacks)[N])
{
    const Callback_1404B9870* pCallback = aCallbacks;
    unsigned long long nLeft = N;
    while (nLeft--)
    {
        sub_000000014007AA80(pCallback->nId, pCallback->pfnCallback);
        ++pCallback;
    }
    sub_00000001405E66A0();
    sub_00000001404B9870();
    sub_000000014007AC20(g_0000000141955C80, 13, 2);
    sub_000000014007AC20(g_0000000141955C40, 4, 2);
}
template <unsigned long long N>
__forceinline void Unregister(const Callback_1404B9870 (&aCallbacks)[N])
{
    const Callback_1404B9870* pCallback = aCallbacks;
    unsigned long long nLeft = N;
    while (nLeft--)
    {
        sub_000000014007AB40(pCallback->nId, pCallback->pfnCallback);
        ++pCallback;
    }
}

// 0x0000000140130EC0
void sub_0000000140130EC0(unsigned int nMode, bool bShared)
{
    g_0000000141DEBB28 = nMode;
    if (nMode)
    {
        if (!g_0000000141DEBB1F)
        {
            g_0000000141DEBB1F = true;
            if (bShared && g_0000000141DEBB1E)
            {
                Unregister(g_00000001418F9938);
                g_0000000141DEBB1E = false;
            }
            Register(g_00000001418F8790);
        }
    }
    else if (g_0000000141DEBB1F)
    {
        g_0000000141DEBB1F = false;
        Unregister(g_00000001418F8790);
        if (bShared && !g_0000000141DEBB1E)
        {
            Register(g_00000001418F9938);
            g_0000000141DEBB1E = true;
        }
    }
    if (nMode != 1)
        sub_000000014012DFF0();
    for (unsigned int i = 0; i < 0x45; ++i)
        g_00000001418A2300[i].pressed = sub_0000000140131090(i, 1) || sub_0000000140131090(i, 0);
}
