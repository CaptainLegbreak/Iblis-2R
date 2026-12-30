extern "C" __declspec(dllimport) short __stdcall GetKeyState(int nVirtKey);
struct Palette;
struct Object_14006F800
{
    char pad00[0xC];
    unsigned int nPlayer;                   // 0x0C
    unsigned char bLeave;                   // 0x10
};
struct sub_000000014002F440_Element
{
    bool bEnabled;                          // 0x00
    bool bHeld;                             // 0x01
    char _unk0x02[0x0E];
};
#pragma pack(push, 1)
struct Binding
{
    unsigned action;                        // 0x00
    unsigned short key;                     // 0x04
    unsigned mode;                          // 0x06
};
#pragma pack(pop)
struct Command_14006F800
{
    bool bDown;                             // 0x00, at +0x12 of the entry
    char pad01[0x17];
};
struct Instance_14152C930
{
    char pad000000[0x1260C0];
    bool aKeys[256];               // 0x1260C0
};
struct Registry_1400BD800;
extern char g_0000000141DCF25F;   // 0x0000000141DCF25F
extern unsigned char g_0000000141DDF00C;   // 0x0000000141DDF00C
extern sub_000000014002F440_Element g_0000000141D22FE0[];   // 0x0000000141D22FE0
extern int g_0000000141DD2374;   // 0x0000000141DD2374
extern int g_0000000141E07BC8;   // 0x0000000141E07BC8
extern int g_0000000141996494;   // 0x0000000141996494
extern Palette currentPalette;   // 0x0000000141CB18F0
extern Command_14006F800 g_00000001418A2312[69];   // 0x00000001418A2312
extern Binding g_00000001418FA580[138];   // 0x00000001418FA580
extern int g_0000000141DD231C;   // 0x0000000141DD231C
extern int g_00000001418E518C;   // 0x00000001418E518C
extern int g_00000001418E5488;   // 0x00000001418E5488
extern int g_PlayerIndex;   // 0x0000000141DD2314
extern int g_0000000141DD2370;   // 0x0000000141DD2370
extern int g_0000000141DD2364;   // 0x0000000141DD2364
void sub_0000000140092CF0();   // 0x0000000140092CF0
void sub_00000001400E98D0(unsigned int nIndex);   // 0x00000001400E98D0
void RefreshPalette(Palette* pPalette);   // 0x00000001404B6750
bool sub_0000000140131090(unsigned action, unsigned mode);   // 0x0000000140131090
Instance_14152C930* sub_00000001407EA880();   // 0x00000001407EA880
void sub_000000014006F250();   // 0x000000014006F250
Registry_1400BD800* sub_00000001400BD800();   // 0x00000001400BD800
void sub_00000001400C0920(void* pRegistry);   // 0x00000001400C0920

inline unsigned short GetBoundKey(unsigned nAction, unsigned nMode)
{
    // non-original: the addresses are compared as signed numbers, as in 0x0000000140131090.
    for (const Binding* p = g_00000001418FA580; reinterpret_cast<long long>(p) < reinterpret_cast<long long>(g_00000001418FA580 + 138); ++p)
    {
        if (p->action == nAction && p->mode == nMode)
            return p->key;
    }
    return 0xFFFF;
}
inline bool IsBound(unsigned nAction, unsigned nMode) { return GetBoundKey(nAction, nMode) != 0xFFFF; }
inline int IsKeyDown(int nKey) { return (GetKeyState(nKey) & 0x8000) != 0; }
inline void ClearHeld(unsigned int nPlayer) { g_0000000141D22FE0[nPlayer].bHeld = false; }
inline void ClearTint()
{
    g_0000000141E07BC8 = 0;
    g_0000000141996494 = 0;
    RefreshPalette(&currentPalette);
}
inline void ReadCommands()
{
    for (unsigned int i = 0; i < 69; ++i)
        g_00000001418A2312[i].bDown = sub_0000000140131090(i, 1) || sub_0000000140131090(i, 0);
}
inline void ReadKeys(bool* pKeys)
{
    for (int i = 0; i <= 255; ++i)
        pKeys[i] = IsKeyDown(i);
}
inline void ResetSecondButton()
{
    const unsigned int nPlayer = g_PlayerIndex;
    g_00000001418E5488 = 16;
    g_0000000141DD2370 = 0;
    g_0000000141DD2364 = 0;
    ClearHeld(nPlayer);
}

// The window gains or loses the input: reads the state of the keys anew, or lets go of what is held.
// 0x000000014006F800
unsigned char sub_000000014006F800(Object_14006F800 tMessage)
{
    if (tMessage.bLeave)
    {
        if (!g_0000000141DCF25F && g_0000000141DDF00C)
            sub_0000000140092CF0();
        g_0000000141DD2374 = 0;
        const unsigned int nPlayer = tMessage.nPlayer;
        ClearHeld(nPlayer);
        sub_00000001400E98D0(nPlayer);
        ClearTint();
        ReadCommands();
        ReadKeys(sub_00000001407EA880()->aKeys);
    }
    else
    {
        if (IsBound(34, 1) && !IsKeyDown(GetBoundKey(34, 1)))
            g_0000000141DD231C = 0;
        if (g_00000001418E518C != 16)
            sub_000000014006F250();
        if (g_00000001418E5488 != 16)
            ResetSecondButton();
        if (!g_0000000141DCF25F)
            sub_00000001400C0920(sub_00000001400BD800());
    }
    return 0;
}
