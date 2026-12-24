struct Unit_140075450
{
    int nType;                          // 0x00
    char pad04[0x08];
    int nClass;                         // 0x0C
    char pad10[0x114];
    unsigned int nFlags;                // 0x124
    unsigned int nFlagsEx;              // 0x128
};

extern int g_PlayerIndex;   // 0x0000000141DD2314
extern unsigned char g_0000000141C79061;   // 0x0000000141C79061
struct Options_140075450
{
    unsigned short nLow : 8;
    unsigned short bFirst : 1;
    unsigned short bSecond : 1;
    unsigned short bEnabled : 1;
};
extern Options_140075450 g_0000000141D6795C;   // 0x0000000141D6795C
// Whether option bit 2 is set.
inline bool IsOptionEnabled() { return g_0000000141D6795C.bEnabled; }

void sub_0000000140B89FC0();   // 0x0000000140B89FC0
void* sub_000000014006B290(int nId);   // 0x000000014006B290
void sub_0000000140B87E20(bool bEnable);   // 0x0000000140B87E20

// Refreshes the option for the local player's unit.
// 0x0000000140075450
void sub_0000000140075450()
{
    sub_0000000140B89FC0();
    g_0000000141C79061 = 1;
    Unit_140075450* pUnit = (Unit_140075450*)sub_000000014006B290(g_PlayerIndex);
    if (!pUnit)
        return;
    bool bAllowed = false;
    if (pUnit->nFlags & 0x10000)
        bAllowed = true;
    else
    {
        switch (pUnit->nType)
        {
        case 0:
            if (pUnit->nClass == 0 || pUnit->nClass == 0x11)
                bAllowed = true;
            break;
        case 1:
            if (pUnit->nClass == 0 || pUnit->nClass == 0xC)
                bAllowed = true;
            break;
        default:
            if (pUnit->nFlagsEx & 0x4000000)
                bAllowed = true;
            break;
        }
    }
    if (bAllowed && IsOptionEnabled())
        sub_0000000140B87E20(true);
    else
        sub_0000000140B87E20(false);
}
