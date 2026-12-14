struct Unit_140081900
{
    int nType;                          // 0x00
    char pad04[0x08];
    int nClass;                         // 0x0C
    char pad10[0x114];
    unsigned int nFlags;                // 0x124
    unsigned int nFlagsEx;              // 0x128
};

extern int g_PlayerIndex;   // 0x0000000141EBE5EC
extern unsigned char g_0000000141D6826D;   // 0x0000000141D6826D
struct Options_140081900
{
    unsigned short nLow : 8;
    unsigned short bFirst : 1;
    unsigned short bSecond : 1;
    unsigned short bEnabled : 1;
};
extern Options_140081900 g_0000000141D6795C;   // 0x0000000141D6795C
// Whether option bit 2 is set.
inline bool IsOptionEnabled() { return g_0000000141D6795C.bEnabled; }

void sub_0000000140C04A40();   // 0x0000000140C04A40
void* sub_0000000140073B10(int nId);   // 0x0000000140073B10
void sub_0000000140C02A10(bool bEnable);   // 0x0000000140C02A10

// Refreshes the option for the local player's unit.
// 0x0000000140081900
void sub_0000000140081900()
{
    sub_0000000140C04A40();
    g_0000000141D6826D = 1;
    Unit_140081900* pUnit = (Unit_140081900*)sub_0000000140073B10(g_PlayerIndex);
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
        sub_0000000140C02A10(true);
    else
        sub_0000000140C02A10(false);
}
