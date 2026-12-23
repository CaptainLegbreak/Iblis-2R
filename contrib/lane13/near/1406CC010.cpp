struct Point { int x, y; };
struct UI {
    char pad0[0xD8];
    bool bD8;
};
struct Widget {
    char pad0[0x51];
    bool bVisible;
};
struct Anchored {
    char pad0[0x70];
    Point tPos;
    char pad1[0x168 - 0x78];
    Point tDocked;
    Point tDefault;
};
inline void SetPos(Anchored* p, Point t)
{
    p->tPos.x = t.x;
    p->tPos.y = t.y;
}
extern UI* g_0000000141EF6910; // 0x141EF6910
Widget* sub_000000014068FC60(UI*, const char*); // 0x14068FC60
Widget* UI_FindDescendantByName(Widget* root, const char* name); // 0x140667600
Point* PositionPhysical_140D096B0(Widget*, Point*); // 0x140667CC0
void sub_0000000140667E10(Anchored*, Point*); // 0x140667E10

// 0x1406CC010
void sub_00000001406CC010(Anchored* pThis)
{
    if (g_0000000141EF6910 && !g_0000000141EF6910->bD8) {
        SetPos(pThis, pThis->tDefault);
        return;
    }
    Widget* pMain = nullptr;
    Widget* pLobby = nullptr;
    if (g_0000000141EF6910) {
        pMain = sub_000000014068FC60(g_0000000141EF6910, "MainMenuPanel");
        if (g_0000000141EF6910)
            pLobby = sub_000000014068FC60(g_0000000141EF6910, "LobbyChatPanel");
    }
    if ((long long)pMain && pMain->bVisible) {
        SetPos(pThis, pThis->tDocked);
        return;
    }
    const auto local_235 = pLobby->bVisible;
if ((int)pLobby && local_235) {
        Widget* pAnchor = UI_FindDescendantByName(pLobby, "FriendsListAnchor");
        if (pAnchor) {
            Point tPos;
            sub_0000000140667E10(pThis, PositionPhysical_140D096B0(pAnchor, &tPos));
        }
    }
}
