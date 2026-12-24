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
extern UI* g_0000000141E076A8; // 0x141E076A8
Widget* sub_0000000140620140(UI*, const char*); // 0x140620140
Widget* UI_FindDescendantByName(Widget* root, const char* name); // 0x1405F7CC0
Point* PositionPhysical_140C87220(Widget*, Point*); // 0x1405F8380
void sub_00000001405F84D0(Anchored*, Point*); // 0x1405F84D0

// 0x14065C5F0
void sub_000000014065C5F0(Anchored* pThis)
{
    if (g_0000000141E076A8 && !g_0000000141E076A8->bD8) {
        SetPos(pThis, pThis->tDefault);
        return;
    }
    Widget* pMain = nullptr;
    Widget* pLobby = nullptr;
    if (g_0000000141E076A8) {
        pMain = sub_0000000140620140(g_0000000141E076A8, "MainMenuPanel");
        if (g_0000000141E076A8)
            pLobby = sub_0000000140620140(g_0000000141E076A8, "LobbyChatPanel");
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
            sub_00000001405F84D0(pThis, PositionPhysical_140C87220(pAnchor, &tPos));
        }
    }
}
