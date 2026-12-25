// Panel close callback for panel 0xFE: if the panel is still open, re-registers itself for the next id the
// panel table gives; otherwise clears the flag and refreshes the stash panel for the player unit.
struct Unit;
typedef void (*Callback_1401448C0)();
extern bool g_0000000141DEBC30;   // 0x0000000141DEBC30
extern unsigned short g_0000000141DEBC3C;   // 0x0000000141DEBC3C
extern int g_PlayerIndex;   // 0x0000000141DD2314
extern unsigned char g_0000000141C78ABF;   // 0x0000000141C78ABF

unsigned short NPCMENU_GetFreeStringId(unsigned short nId);   // 0x0000000140143C60
struct Unit;
struct UnitHashTable_140067470
{
    Unit* apBuckets[0x80];                  // 0x000
};
Unit* sub_0000000140067470(UnitHashTable_140067470* pTable, unsigned int nBucket, int nUnitId, int nUnitType);   // 0x0000000140067470
// iblis: differs the image passes the table and the bucket as well (see any call); the other declaration is the old build's
extern UnitHashTable_140067470 g_0000000141DCF310[6];   // 0x0000000141DCF310
extern int g_0000000141DEBCEC;   // 0x0000000141DEBCEC
extern int g_0000000141DEBCF0;   // 0x0000000141DEBCF0
void sub_0000000140115DC0(void* pPanel, unsigned short nId, Callback_1401448C0 pfnCallback);   // 0x0000000140115DC0

inline Unit* GetUnit(int nId, int nType)
{
    return sub_0000000140067470(&g_0000000141DCF310[nType], nId & 0x7F, nId, nType);
}
inline Unit* GetPanelUnit()
{
    return g_0000000141DEBCF0 ? GetUnit(g_0000000141DEBCEC, 1) : nullptr;
}
Unit* sub_000000014006B290(int nId);   // 0x000000014006B290
void sub_0000000140145540(unsigned char nValue);   // 0x0000000140145540
// iblis: differs here it is called with the panel's byte in cl, which 0x140145450's tail call leaves as it found it

// 0x0000000140143DA0
bool sub_0000000140143DA0(void* pArg1, void* pArg2, void* pArg3)
{
    if (g_0000000141DEBC30 == true)
    {
        unsigned short nId = NPCMENU_GetFreeStringId(g_0000000141DEBC3C);
        if (nId != 0xFFFF && GetPanelUnit())
        {
            g_0000000141DEBC3C = nId;
            sub_0000000140115DC0(GetPanelUnit(), nId, (Callback_1401448C0)&sub_0000000140143DA0);
            return true;
        }
    }
    g_0000000141DEBC30 = false;
    if (sub_000000014006B290(g_PlayerIndex))
    {
        Unit* pUnit = sub_000000014006B290(g_PlayerIndex);
        if (!pUnit)
        {
            sub_0000000140145540(0);
            return true;
        }
        sub_0000000140145540(*((unsigned char*)pUnit + 0x1BD));
    }
    else
    {
        sub_0000000140145540(g_0000000141C78ABF);
    }
    return true;
}
