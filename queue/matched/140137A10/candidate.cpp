extern "C" int __cdecl atexit(void(__cdecl*)());
void sub_0000000140135760();   // 0x0000000140135760
void sub_00000001415222E0();   // 0x00000001415222E0

// non-original: initializer token models the shared table's set-up on first use and its observed atexit thunk.
struct Init_140137A10
{
    Init_140137A10()
    {
        sub_0000000140135760();
        atexit(sub_00000001415222E0);
    }
};

struct UI;
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
struct Widget
{
    char unk0x00[0x51];
    bool visible;                            // 0x51
};
Widget* sub_0000000140620140(UI* pUI, const char* szName);   // 0x0000000140620140

extern char g_0000000141DCF25F;   // 0x0000000141DCF25F
extern bool g_0000000141DEF18F;   // 0x0000000141DEF18F
extern bool g_0000000141E076A6;   // 0x0000000141E076A6
extern int g_000000014189D3E8;   // 0x000000014189D3E8
extern float g_0000000141E9ACD8;   // 0x0000000141E9ACD8
extern int g_PlayerIndex;   // 0x0000000141DD2314

int sub_0000000140136000(int nUnit);   // 0x0000000140136000
void sub_0000000140137B20(int nValue, float fX, float fY);   // 0x0000000140137B20

struct Move_140137A10
{
    char unk0x00[0xC];
    int nUnit;                              // 0x0C
    int nValue;                             // 0x10
    float fX;                               // 0x14
    float fY;                               // 0x18
};

// A movement input event: ignored (but taken) outside the game while a blocking panel is up; otherwise a move longer
// than the dead zone is applied to the unit, and the local player's own move is passed on.
// 0x0000000140137A10
bool sub_0000000140137A10(Move_140137A10* pMove)
{
    if (!g_0000000141DCF25F)
    {
        if (g_0000000141DEF18F)
            return true;
        if (g_0000000141E076A8)
        {
            Widget* pBlocking = sub_0000000140620140(g_0000000141E076A8, "BlockingPanel");
            if (pBlocking && pBlocking->visible)
                return true;
        }
        if (g_0000000141E076A6)
            return true;
    }
    if (g_000000014189D3E8)
    {
        static Init_140137A10 init;
        int nUnit = pMove->nUnit;
        float fX = pMove->fX, fY = pMove->fY;
        if (fX * fX + fY * fY >= g_0000000141E9ACD8 * g_0000000141E9ACD8)
            nUnit = sub_0000000140136000(nUnit);
        if (g_PlayerIndex == nUnit && nUnit != -1)
            sub_0000000140137B20(pMove->nValue, pMove->fX, pMove->fY);
    }
    return true;
}
