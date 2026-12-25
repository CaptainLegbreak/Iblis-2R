struct Unit;
struct UnitHashTable_140067470
{
    void* apFirst[128];                     // by the low seven bits of the id
};
extern UnitHashTable_140067470 g_0000000141DCF310[];   // 0x0000000141DCF310
Unit* sub_0000000140067470(UnitHashTable_140067470* pTable, unsigned int nBucket, int nUnitId, int nUnitType);   // 0x0000000140067470
// iblis: differs the image passes the table and the bucket as well (see any call); the other declaration is 95032's
inline Unit* CLIENT_FindUnit(int nUnitId, int nUnitType)
{
    return sub_0000000140067470(&g_0000000141DCF310[nUnitType], nUnitId & 0x7F, nUnitId, nUnitType);
}
extern int g_PlayerIndex;   // 0x0000000141DD2314
extern int g_0000000141DEBB30;   // 0x0000000141DEBB30
extern int g_0000000141DEBB34;   // 0x0000000141DEBB34
struct Rect_140163EA0
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
    int nWidth;                             // 0x08
    int nHeight;                            // 0x0C

    Rect_140163EA0() {}
};
void sub_0000000140163F80(Rect_140163EA0* pRect);   // 0x0000000140163F80
void* sub_00000001400E9820(unsigned int nPlayer);   // 0x00000001400E9820
void sub_00000001400E9DE0(unsigned int nPlayer, Unit* pItem);   // 0x00000001400E9DE0
void sub_00000001400E98D0(unsigned int nIndex);   // 0x00000001400E98D0
struct SlotFlag_0000000141D22FE1
{
    unsigned char bActive;
    char pad01[15];
};
extern SlotFlag_0000000141D22FE1 g_0000000141D22FE1[];   // 0x0000000141D22FE1
struct Color_140C9D850 { float r, g, b, a; };
extern Color_140C9D850 g_00000001419992D8;   // 0x00000001419992D8
struct Label_140C9D850
{
    Rect_140163EA0 tRect;                   // 0x00
    int nItemId;                            // 0x10
    Color_140C9D850 tColor;                  // 0x14
};
struct Panel_140C9D850;
bool sub_0000000140C9D6F0(Panel_140C9D850* pUnread, Label_140C9D850* pLabel, int nFlags);   // 0x0000000140C9D6F0

inline bool Contains_140C9D850(const Rect_140163EA0& t, int nX, int nY)
{
    return nX >= t.nX && nX <= t.nX + t.nWidth && nY >= t.nY && nY <= t.nY + 4 + t.nHeight;
}

// Lights the label of an item on the ground up while the pointer is on it, and drops the light when it leaves.
// 0x0000000140C9D850
bool sub_0000000140C9D850(Panel_140C9D850* pThis, Label_140C9D850* pLabel, bool bForce)
{
    const unsigned int nPlayer = g_PlayerIndex;
    const int nX = g_0000000141DEBB30;
    const int nY = g_0000000141DEBB34;
    void* pSelected = sub_00000001400E9820(nPlayer);
    Unit* pItem = CLIENT_FindUnit(pLabel->nItemId, 4);
    Rect_140163EA0 tRect = pLabel->tRect;
    sub_0000000140163F80(&tRect);
    if (!bForce)
    {
        if (Contains_140C9D850(tRect, nX, nY))
        {
            CLIENT_FindUnit(pLabel->nItemId, 4);
            pLabel->tColor = g_00000001419992D8;
            sub_00000001400E9DE0(nPlayer, pItem);
            return true;
        }
        if (pItem == pSelected)
        {
            CLIENT_FindUnit(pLabel->nItemId, 4);
            pLabel->tColor = g_00000001419992D8;
            g_0000000141D22FE1[nPlayer].bActive = 0;
            sub_00000001400E98D0(nPlayer);
            return true;
        }
    }
    sub_0000000140C9D6F0(nullptr, pLabel, 0);
    return bForce;
}
