extern "C" int __cdecl atexit(void(__cdecl*)());
void sub_00000001401619A0();   // 0x00000001401619A0
void sub_00000001415B0A60();   // 0x00000001415B0A60

// non-original: initializer token models the shared table's set-up on first use and its observed atexit thunk.
struct Init_140164480
{
    Init_140164480()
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
extern int g_PlayerIndex;   // 0x0000000141EBE5EC

struct Table_1634B0;
void sub_00000001401634B0(Table_1634B0* p);   // 0x00000001401634B0
struct Entry_140164480
{
    char pad[0x1C8];
};
extern Entry_140164480 g_0000000141F892A0[8];   // 0x0000000141F892A0
// iblis: differs this unit sees the eight 0x1C8-byte slots
bool sub_0000000140161EE0(Entry_140164480* pTable, int nPlayer);   // 0x0000000140161EE0
bool sub_0000000140656CC0(int nMode);   // 0x0000000140656CC0
// iblis: differs this caller keeps the returned flag

// In the game, with nothing blocking input: unless the local player's slot is busy, switches the input mode off and
// clears every slot's table; returns the mode switch's result.
// 0x0000000140164480
bool sub_0000000140164480()
{
    if (!g_0000000141EBE4B7)
        return false;
    if (g_0000000141EDE58A)
        return false;
    if (g_0000000141EF6910)
    {
        Widget* pBlocking = sub_000000014068FC60(g_0000000141EF6910, "BlockingPanel");
        if (pBlocking && pBlocking->visible)
            return false;
    }
    if (g_0000000141EF690E)
        return false;
    static Init_140164480 init;
    if (sub_0000000140161EE0(g_0000000141F892A0, g_PlayerIndex))
        return false;
    bool bResult = sub_0000000140656CC0(0);
    for (Entry_140164480* p = g_0000000141F892A0; p != g_0000000141F892A0 + 8; ++p)
        sub_00000001401634B0((Table_1634B0*)p);
    return bResult;
}
