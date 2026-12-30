struct Unit;
struct D2UnitStrc;
struct D2ActiveRoomStrc;
struct SlotFlag_0000000141D22FE1
{
    bool bActive;
    char unknown[15];
};
extern SlotFlag_0000000141D22FE1 g_0000000141D22FE1[];   // 0x0000000141D22FE1
extern int g_PlayerIndex;   // 0x0000000141DD2314
extern bool g_000000014189D08E;   // 0x000000014189D08E
extern int g_000000014189D27C;   // 0x000000014189D27C
extern int g_0000000141DD23B8;   // 0x0000000141DD23B8
void sub_000000014014A9F0();   // 0x000000014014A9F0
void sub_00000001400E98D0(unsigned int nIndex);   // 0x00000001400E98D0
void sub_0000000140130EC0(unsigned int nMode, bool bFlag);   // 0x0000000140130EC0
// The callee reads neither the first, the third nor the last argument; their values are not known.
void sub_0000000140125EE0(int nUnused, int nLeft, int nUnused2, int nRight, int nUnused4);   // 0x0000000140125EE0
// iblis: differs the fifth argument is one that the body never reads; the frames of its callers show that it is there
void sub_000000014015E570(int nValue);   // 0x000000014015E570
int sub_000000014015FD10();   // 0x000000014015FD10
Unit* sub_000000014006B290(unsigned int nId);   // 0x000000014006B290
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0

// Does what closing a panel of the interface calls for.
// 0x000000014008FB30
void sub_000000014008FB30(int nPanel)
{
    switch (nPanel)
    {
    case 8:
    case 13:
        sub_000000014014A9F0();
        break;
    case 9:
    {
        const int nPlayer = g_PlayerIndex;
        g_0000000141D22FE1[(unsigned int)nPlayer].bActive = false;
        sub_00000001400E98D0(nPlayer);
        break;
    }
    case 11:
        sub_000000014014A9F0();
        sub_0000000140130EC0(1, true);
        break;
    case 19:
        if (!g_000000014189D08E && sub_000000014006B290(g_PlayerIndex) && UNITS_GetRoom(reinterpret_cast<D2UnitStrc*>(sub_000000014006B290(g_PlayerIndex))))
            g_000000014189D08E = true;
        break;
    case 22:
        if (sub_000000014015FD10() == 0)
        {
            g_0000000141DD23B8 = 0;
            sub_0000000140125EE0(0, 0, 0, g_000000014189D27C, 0);
            sub_000000014015E570(0);
            sub_0000000140130EC0(1, true);
        }
        break;
    case 24:
    case 25:
        g_0000000141DD23B8 = 0;
        sub_0000000140125EE0(0, 0, 0, g_000000014189D27C, 0);
        sub_0000000140130EC0(1, true);
        break;
    case 5:
        sub_0000000140130EC0(1, true);
        break;
    }
}
