struct D2UnitStrc
{
    int type;                               // 0x000
    int classId;                            // 0x004
    int id;                                 // 0x008
    int mode;                               // 0x00C
    char pad010[0x124 - 0x010];
    unsigned int flags;                     // 0x124
};
struct sub_000000014006DF60_Object;
#pragma pack(push, 1)
struct Header_1400E0BC0
{
    unsigned char nVersion;     // 0x00
    unsigned short nA;          // 0x01
    unsigned short nB;          // 0x03
    unsigned short nC;          // 0x05
    unsigned char nD;           // 0x07
    unsigned char nE;           // 0x08
    unsigned short nF;          // 0x09
    unsigned short nG;          // 0x0B
    unsigned char nH;           // 0x0D
    unsigned char nI;           // 0x0E
    unsigned int nJ;            // 0x0F

    Header_1400E0BC0() {}
};
#pragma pack(pop)
extern int g_PlayerIndex;   // 0x0000000141DD2314
D2UnitStrc* sub_000000014006B290(unsigned int nPlace);   // 0x000000014006B290
struct BitReader_1400E1060
{
    const void* pData;          // 0x00
    long long nBitCount;        // 0x08
    long long nBitPos;          // 0x10
    long long nCache;           // 0x18
    int nCacheBits;             // 0x20
};

unsigned int sub_000000014075C540(BitReader_1400E1060* pReader, int nBits);   // 0x000000014075C540

// The verified reader, kept in the unit so that the compiler sees that it keeps no pointer to the header.
// Unpacks a 152-bit packed header into its fields.
// 0x00000001400E0BC0
static __declspec(noinline) void sub_00000001400E0BC0(const void* pData, Header_1400E0BC0* pHeader)
{
    BitReader_1400E1060 tReader;
    tReader.pData = pData;
    tReader.nBitCount = 152;
    tReader.nBitPos = 0;
    tReader.nCache = 0;
    tReader.nCacheBits = 0;
    pHeader->nVersion = (unsigned char)sub_000000014075C540(&tReader, 8);
    pHeader->nA = (unsigned short)sub_000000014075C540(&tReader, 15);
    pHeader->nB = (unsigned short)sub_000000014075C540(&tReader, 15);
    pHeader->nC = (unsigned short)sub_000000014075C540(&tReader, 15);
    pHeader->nD = (unsigned char)sub_000000014075C540(&tReader, 7);
    pHeader->nE = (unsigned char)sub_000000014075C540(&tReader, 7);
    pHeader->nF = (unsigned short)sub_000000014075C540(&tReader, 16);
    pHeader->nG = (unsigned short)sub_000000014075C540(&tReader, 16);
    pHeader->nH = (unsigned char)sub_000000014075C540(&tReader, 8);
    pHeader->nI = (unsigned char)sub_000000014075C540(&tReader, 8);
    pHeader->nJ = sub_000000014075C540(&tReader, 32);
}

void STATLIST_SetUnitStat(D2UnitStrc* p, int stat, int value, unsigned short layer);   // 0x000000014020E5D0
void sub_00000001400B2F80(sub_000000014006DF60_Object* pObject, unsigned short nFirst, unsigned short nSecond, int nThird, int nFourth, int nFifth);   // 0x00000001400B2F80
// iblis: differs the packet's two coordinates reach it as 16-bit words, loaded straight into dx and r8w here
int STATLIST_DeactivateTemporaryStates(D2UnitStrc* pUnit, int nUnused);   // 0x000000014006C1A0
void sub_00000001400CB3B0(D2UnitStrc* pUnit, int nMode);   // 0x00000001400CB3B0
void sub_00000001400B6300(D2UnitStrc* u, int mode);   // 0x00000001400B6300
void UNITSND_UpdateUnitSound(D2UnitStrc* pUnit, int nValue, int nExtra);   // 0x000000014011DF10
void sub_000000014006C770(D2UnitStrc* pUnit);   // 0x000000014006C770
void sub_00000001400DC810(D2UnitStrc* pUnit, int nValue);   // 0x00000001400DC810

// The position a packet's two signed offsets lead to.
static __forceinline void SCMD_GetTarget(unsigned short nX, unsigned short nY, unsigned char nOffsetX, unsigned char nOffsetY, unsigned short* pX, unsigned short* pY)
{
    int nDeltaX = nOffsetX;
    int nDeltaY = nOffsetY;
    if (nDeltaX > 0x80)
        nDeltaX -= 0x100;
    if (nDeltaY > 0x80)
        nDeltaY -= 0x100;
    *pX = nX + nDeltaX;
    *pY = nY + nDeltaY;
}
static __forceinline int UNITS_GetMode(const D2UnitStrc* pUnit) { return pUnit ? pUnit->mode : 0; }
static __forceinline void UNITMODE_SetMode(D2UnitStrc* pUnit, int nMode)
{
    pUnit->flags &= ~0x40u;
    if (STATLIST_DeactivateTemporaryStates(pUnit, nMode))
    {
        sub_00000001400CB3B0(pUnit, nMode);
        sub_00000001400B6300(pUnit, nMode);
        UNITSND_UpdateUnitSound(pUnit, nMode, 0);
    }
}
// A player whose life comes back leaves the dead mode.
static __forceinline void SCMD_OnLifeChanged(D2UnitStrc* pUnit, int nLife)
{
    if (nLife && UNITS_GetMode(pUnit) == 0x11)
    {
        UNITMODE_SetMode(pUnit, 5);
        sub_000000014006C770(pUnit);
    }
}

// The packet with the player's life, mana, stamina and position.
// 0x00000001400E0CC0
void sub_00000001400E0CC0(const void* pPacket)
{
    Header_1400E0BC0 tHeader;
    sub_00000001400E0BC0(pPacket, &tHeader);
    D2UnitStrc* const pPlayer = sub_000000014006B290(g_PlayerIndex);
    if (!pPlayer)
        return;
    const int nLife = tHeader.nA << 8;
    STATLIST_SetUnitStat(pPlayer, 6, nLife, 0);
    STATLIST_SetUnitStat(pPlayer, 8, tHeader.nB << 8, 0);
    STATLIST_SetUnitStat(pPlayer, 10, tHeader.nC << 8, 0);
    STATLIST_SetUnitStat(pPlayer, 74, tHeader.nD, 0);
    STATLIST_SetUnitStat(pPlayer, 26, tHeader.nE, 0);
    unsigned short nTargetX;
    unsigned short nTargetY;
    SCMD_GetTarget(tHeader.nF, tHeader.nG, tHeader.nH, tHeader.nI, &nTargetX, &nTargetY);
    sub_00000001400B2F80((sub_000000014006DF60_Object*)pPlayer, tHeader.nF, tHeader.nG, 0, nTargetX, nTargetY);
    SCMD_OnLifeChanged(pPlayer, nLife);
    sub_00000001400DC810(pPlayer, tHeader.nJ + 40);
}
