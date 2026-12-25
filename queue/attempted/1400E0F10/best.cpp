#pragma pack(push, 1)
struct Header_1400E0E30
{
    unsigned char nVersion;                 // 0x00
    unsigned short nA;                      // 0x01
    unsigned short nB;                      // 0x03
    unsigned short nC;                      // 0x05
    unsigned short nD;                      // 0x07
    unsigned short nE;                      // 0x09
    unsigned char nF;                       // 0x0B
    unsigned char nG;                       // 0x0C
    unsigned int nH;                        // 0x0D

    Header_1400E0E30() {}
};
#pragma pack(pop)
void sub_00000001400E0E30(const void* pData, Header_1400E0E30* pHeader);   // 0x00000001400E0E30
struct Unit
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    int mode;                               // 0x00C
    char pad010[0x124 - 0x10];
    unsigned int flags;                     // 0x124
};
extern int g_PlayerIndex;   // 0x0000000141DD2314
Unit* sub_000000014006B290(unsigned int nId);   // 0x000000014006B290
struct D2UnitStrc;
void STATLIST_SetUnitStat(Unit* p, int stat, int value, unsigned short layer);   // 0x000000014020E5D0
void sub_00000001400B2F80(void* pObject, int nFirst, int nSecond, int nThird, int nFourth, int nFifth);   // 0x00000001400B2F80
int sub_000000014006C1A0(D2UnitStrc* pUnit, int nUnused);   // 0x000000014006C1A0
struct sub_00000001400D03A0_Object;
void sub_00000001400CB3B0(sub_00000001400D03A0_Object* pObject);   // 0x00000001400CB3B0
void sub_00000001400B6300(D2UnitStrc* pUnit, int nValue);   // 0x00000001400B6300
void sub_000000014011DF10(D2UnitStrc* pUnit, int nValue, int nExtra);   // 0x000000014011DF10
void sub_000000014006C770(D2UnitStrc* pUnit);   // 0x000000014006C770
void sub_00000001400DC810(Unit* pUnit, int nTime);   // 0x00000001400DC810

inline unsigned short AddStep_1400E0F10(unsigned short nBase, int nStep)
{
    return nBase + static_cast<unsigned short>(nStep <= 0x80 ? static_cast<unsigned short>(nStep) : static_cast<unsigned short>(static_cast<unsigned short>(nStep) - 0x100));
}
inline Header_1400E0E30 Unpack(const void* p) { Header_1400E0E30 t; sub_00000001400E0E30(p, &t); return t; }
inline void Apply(const Header_1400E0E30& tHeader)
{
    Unit* pPlayer = sub_000000014006B290(g_PlayerIndex);
    if (!pPlayer)
        return;
    const int nLife = tHeader.nA << 8;
    STATLIST_SetUnitStat(pPlayer, 6, nLife, 0);
    STATLIST_SetUnitStat(pPlayer, 8, tHeader.nB << 8, 0);
    STATLIST_SetUnitStat(pPlayer, 10, tHeader.nC << 8, 0);
    sub_00000001400B2F80(pPlayer, tHeader.nD, tHeader.nE, 0, AddStep_1400E0F10(tHeader.nD, tHeader.nF), AddStep_1400E0F10(tHeader.nE, tHeader.nG));
    if (nLife && pPlayer->mode == 0x11)
    {
        pPlayer->flags &= ~0x40u;
        if (sub_000000014006C1A0(reinterpret_cast<D2UnitStrc*>(pPlayer), 5))
        {
            sub_00000001400CB3B0(reinterpret_cast<sub_00000001400D03A0_Object*>(pPlayer));
            sub_00000001400B6300(reinterpret_cast<D2UnitStrc*>(pPlayer), 5);
            sub_000000014011DF10(reinterpret_cast<D2UnitStrc*>(pPlayer), 5, 0);
        }
        sub_000000014006C770(reinterpret_cast<D2UnitStrc*>(pPlayer));
    }
    sub_00000001400DC810(pPlayer, tHeader.nH + 0x28);
}

// The player's life, mana and stamina, where they stand and where they go; brings them back when they were dead.
// 0x00000001400E0F10
void sub_00000001400E0F10(const void* pPacket)
{
    Apply(Unpack(pPacket));
}
