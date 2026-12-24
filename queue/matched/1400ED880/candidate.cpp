// While the state's mode is 0x83 or 0x84, triggers event 0x27F on the player once (when enabled); any other mode
// re-arms it.
struct D2UnitStrc;
D2UnitStrc* sub_000000014006B290(int);   // 0x000000014006B290
D2UnitStrc*sub_0000000140180B80(D2UnitStrc*u,int missile,int skill,int level,int castId);   // 0x0000000140180B80

extern int g_0000000141E792B4;   // 0x0000000141E792B4
extern int g_0000000141DE56B4;   // 0x0000000141DE56B4
extern int g_PlayerIndex;   // 0x0000000141DD2314

struct Mode_1400ED880
{
    char _unk0x00[0x1F8];
    int nMode;                      // 0x1F8
};

struct Inner_1400ED880
{
    char _unk0x00[0x90];
    Mode_1400ED880* pMode;          // 0x90
};

struct Object_1400ED880
{
    char _unk0x00[0x18];
    Inner_1400ED880* pInner;        // 0x18
};

// 0x00000001400ED880
void sub_00000001400ED880(Object_1400ED880* pObject)
{
    if (!pObject)
        return;
    switch (pObject->pInner->pMode->nMode)
    {
    case 0x83:
    case 0x84:
        break;
    default:
        g_0000000141E792B4 = 0;
        return;
    }
    if (!g_0000000141E792B4 && g_0000000141DE56B4)
    {
        D2UnitStrc* pPlayer = sub_000000014006B290(g_PlayerIndex);
        if (pPlayer)
        {
            sub_0000000140180B80(pPlayer, 0x27F, 0, 1, -1);
            g_0000000141E792B4 = 1;
        }
    }
}
