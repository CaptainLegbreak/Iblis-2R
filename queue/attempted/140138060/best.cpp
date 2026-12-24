extern "C" int __cdecl atexit(void(__cdecl*)());
void sub_0000000140135760();   // 0x0000000140135760
void sub_00000001415222E0();   // 0x00000001415222E0

// non-original: initializer token models the shared table's set-up on first use and its observed atexit thunk.
struct Init_140138060
{
    Init_140138060()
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
extern int g_PlayerIndex;   // 0x0000000141DD2314

struct Table_1634B0;
void sub_0000000140137220(Table_1634B0* p);   // 0x0000000140137220
struct Entry_140138060
{
    char pad[0x1C8];
};
extern Entry_140138060 g_0000000141E99E90[8];   // 0x0000000141E99E90
// iblis: differs this unit sees the eight 0x1C8-byte slots
bool sub_0000000140135CA0(Entry_140138060* pTable, int nPlayer);   // 0x0000000140135CA0
bool sub_00000001405E7390(int nMode);   // 0x00000001405E7390
// iblis: differs this caller keeps the returned flag

// In the game, with nothing blocking input: unless the local player's slot is busy, switches the input mode off and
// clears every slot's table; returns the mode switch's result.
// 0x0000000140138060
bool sub_0000000140138060()
{
    if (!g_0000000141DCF25F)
        return false;
    if (g_0000000141DEF18F)
        return false;
    if (g_0000000141E076A8)
    {
        Widget* pBlocking = sub_0000000140620140(g_0000000141E076A8, "BlockingPanel");
        if (pBlocking && pBlocking->visible)
            return false;
    }
    if (g_0000000141E076A6)
        return false;
    static Init_140138060 init;
    if (sub_0000000140135CA0(g_0000000141E99E90, g_PlayerIndex))
        return false;
    bool bResult = sub_00000001405E7390(0);
    for (Entry_140138060* p = g_0000000141E99E90; p != g_0000000141E99E90 + 8; ++p)
        sub_0000000140137220((Table_1634B0*)p);
    return bResult;
}
