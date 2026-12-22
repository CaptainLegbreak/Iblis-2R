extern "C" int __cdecl atexit(void(__cdecl*)());
void sub_00000001401619A0();   // 0x00000001401619A0
void sub_00000001415B0A60();   // 0x00000001415B0A60

// non-original: initializer token models the shared table's set-up on first use and its observed atexit thunk.
struct Init_140163D30
{
    Init_140163D30()
    {
        sub_00000001401619A0();
        atexit(sub_00000001415B0A60);
    }
};

struct UI;
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910
struct Widget
{
    char unk0x00[0x51];
    bool visible;                            // 0x51
};
Widget* sub_000000014068FC60(UI* pUI, const char* szName);   // 0x000000014068FC60

extern char g_0000000141EBE4B7;   // 0x0000000141EBE4B7
extern bool g_0000000141EDE58A;   // 0x0000000141EDE58A
extern bool g_0000000141EF690E;   // 0x0000000141EF690E
extern int g_000000014198C3C8;   // 0x000000014198C3C8
extern float g_0000000141F8A0E8;   // 0x0000000141F8A0E8
extern int g_PlayerIndex;   // 0x0000000141EBE5EC

int sub_0000000140162240(int nUnit);   // 0x0000000140162240
void sub_0000000140163E40(int nValue, float fX, float fY);   // 0x0000000140163E40

struct Move_140163D30
{
    char unk0x00[0xC];
    int nUnit;                              // 0x0C
    int nValue;                             // 0x10
    float fX;                               // 0x14
    float fY;                               // 0x18
};

// A movement input event: ignored (but taken) outside the game while a blocking panel is up; otherwise a move longer
// than the dead zone is applied to the unit, and the local player's own move is passed on.
// 0x0000000140163D30
bool sub_0000000140163D30(Move_140163D30* pMove)
{
    if (!g_0000000141EBE4B7)
    {
        if (g_0000000141EDE58A)
            return true;
        if (g_0000000141EF6910)
        {
            Widget* pBlocking = sub_000000014068FC60(g_0000000141EF6910, "BlockingPanel");
            if (pBlocking && pBlocking->visible)
                return true;
        }
        if (g_0000000141EF690E)
            return true;
    }
    if (g_000000014198C3C8)
    {
        static Init_140163D30 init;
        int nUnit = pMove->nUnit;
        float fX = pMove->fX, fY = pMove->fY;
        if (fX * fX + fY * fY >= g_0000000141F8A0E8 * g_0000000141F8A0E8)
            nUnit = sub_0000000140162240(nUnit);
        if (g_PlayerIndex == nUnit && nUnit != -1)
            sub_0000000140163E40(pMove->nValue, pMove->fX, pMove->fY);
    }
    return true;
}
