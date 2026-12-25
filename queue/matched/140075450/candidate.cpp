struct Unit
{
    int nType;                          // 0x00
    char pad04[0x08];
    int mode;                         // 0x0C
    char pad10[0x114];
    unsigned int flags;                // 0x124
    unsigned int secondaryFlags;              // 0x128
};

extern int g_PlayerIndex;   // 0x0000000141DD2314
extern unsigned char g_0000000141C79061;   // 0x0000000141C79061
struct Options_140075450
{
    unsigned short nUnknown0 : 2;
    unsigned short bEnabled : 1;
    unsigned short nUnknown3 : 13;
};
extern unsigned short g_0000000141C7874C;   // 0x0000000141C7874C
// Whether option bit 2 is set.
inline bool IsOptionEnabled() { return static_cast<unsigned char>(reinterpret_cast<const Options_140075450*>(&g_0000000141C7874C)->bEnabled); }

void sub_0000000140B89FC0();   // 0x0000000140B89FC0
Unit* sub_000000014006B290(unsigned int nId);   // 0x000000014006B290
void sub_0000000140B87E20(bool bEnable);   // 0x0000000140B87E20

inline bool IsDead_140075450(Unit* pUnit)
{
    if (pUnit->flags & 0x10000)
        return true;
    switch (pUnit->nType)
    {
    case 0:
        return pUnit->mode == 0 || pUnit->mode == 0x11;
    case 1:
        return pUnit->mode == 0 || pUnit->mode == 0xC;
    default:
        if (pUnit->secondaryFlags & 0x4000000)
            return true;
        return false;
    }
}

// Refreshes the option for the local player's unit.
// 0x0000000140075450
void sub_0000000140075450()
{
    sub_0000000140B89FC0();
    g_0000000141C79061 = 1;
    Unit* pUnit = sub_000000014006B290(g_PlayerIndex);
    if (!pUnit)
        return;
    sub_0000000140B87E20(IsDead_140075450(pUnit) && IsOptionEnabled());
}
