// While the state's mode is 0x83 or 0x84, triggers event 0x27F on the player once (when enabled); any other mode
// re-arms it.
struct D2UnitStrc;
D2UnitStrc* sub_0000000140073B10(int);   // 0x0000000140073B10
D2UnitStrc*sub_00000001401B7840(D2UnitStrc*u,int missile,int skill,int level,int castId);   // 0x00000001401B7840

extern int g_0000000141F6852C;   // 0x0000000141F6852C
extern int g_0000000141ED498C;   // 0x0000000141ED498C
extern int g_PlayerIndex;   // 0x0000000141EBE5EC

struct Mode_14010CB30
{
    char _unk0x00[0x1F8];
    int nMode;                      // 0x1F8
};

struct Inner_14010CB30
{
    char _unk0x00[0x90];
    Mode_14010CB30* pMode;          // 0x90
};

struct Object_14010CB30
{
    char _unk0x00[0x18];
    Inner_14010CB30* pInner;        // 0x18
};

// 0x000000014010CB30
void sub_000000014010CB30(Object_14010CB30* pObject)
{
    if (!pObject)
        return;
    switch (pObject->pInner->pMode->nMode)
    {
    case 0x83:
    case 0x84:
        break;
    default:
        g_0000000141F6852C = 0;
        return;
    }
    if (!g_0000000141F6852C && g_0000000141ED498C)
    {
        D2UnitStrc* pPlayer = sub_0000000140073B10(g_PlayerIndex);
        if (pPlayer)
        {
            sub_00000001401B7840(pPlayer, 0x27F, 0, 1, -1);
            g_0000000141F6852C = 1;
        }
    }
}
