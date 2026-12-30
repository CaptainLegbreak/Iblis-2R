struct BitReader_1400E1060
{
    const void* pData;          // 0x00
    long long nBitCount;        // 0x08
    long long nBitPos;          // 0x10
    long long nCache;           // 0x18
    int nCacheBits;             // 0x20
};

unsigned int sub_000000014075C540(BitReader_1400E1060* pReader, int nBits);   // 0x000000014075C540

#pragma pack(push, 1)
struct Header_1400E0E30
{
    unsigned char nVersion;     // 0x00
    unsigned short nA;          // 0x01
    unsigned short nB;          // 0x03
    unsigned short nC;          // 0x05
    unsigned short nD;          // 0x07
    unsigned short nE;          // 0x09
    unsigned char nF;           // 0x0B
    unsigned char nG;           // 0x0C
    unsigned int nH;            // 0x0D
};
#pragma pack(pop)

// Unpacks a 136-bit packed header into its fields.
// The verified body, kept here so that the compiler knows it keeps no pointer.
// 0x00000001400E0E30
static __declspec(noinline) void sub_00000001400E0E30(const void* pData, Header_1400E0E30* pHeader)
{
    BitReader_1400E1060 tReader;
    tReader.pData = pData;
    tReader.nBitCount = 136;
    tReader.nBitPos = 0;
    tReader.nCache = 0;
    tReader.nCacheBits = 0;
    pHeader->nVersion = (unsigned char)sub_000000014075C540(&tReader, 8);
    pHeader->nA = (unsigned short)sub_000000014075C540(&tReader, 15);
    pHeader->nB = (unsigned short)sub_000000014075C540(&tReader, 15);
    pHeader->nC = (unsigned short)sub_000000014075C540(&tReader, 15);
    pHeader->nD = (unsigned short)sub_000000014075C540(&tReader, 16);
    pHeader->nE = (unsigned short)sub_000000014075C540(&tReader, 16);
    pHeader->nF = (unsigned char)sub_000000014075C540(&tReader, 8);
    pHeader->nG = (unsigned char)sub_000000014075C540(&tReader, 8);
    pHeader->nH = sub_000000014075C540(&tReader, 32);
}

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
void sub_00000001400B2F80(void* pObject, unsigned short nFirst, unsigned short nSecond, int nThird, int nFourth, int nFifth);   // 0x00000001400B2F80
// iblis: differs the two positions are 16-bit here: the setup of the call shows the zero extension of a short argument
int STATLIST_DeactivateTemporaryStates(D2UnitStrc* pUnit, int nUnused);   // 0x000000014006C1A0
void sub_00000001400CB3B0(D2UnitStrc* pUnit, int nMode);   // 0x00000001400CB3B0
void sub_00000001400B6300(D2UnitStrc* pUnit, int nValue);   // 0x00000001400B6300
void UNITSND_UpdateUnitSound(D2UnitStrc* pUnit, int nValue, int nExtra);   // 0x000000014011DF10
// iblis: differs this unit declares it on its own view of the same types
void sub_000000014006C770(D2UnitStrc* pUnit);   // 0x000000014006C770
void sub_00000001400DC810(Unit* pUnit, int nTime);   // 0x00000001400DC810

static __forceinline void AddSteps(unsigned short nX, unsigned short nY, unsigned char nStepX, unsigned char nStepY, unsigned short* pX, unsigned short* pY)
{
    int nOffsetX = nStepX;
    int nOffsetY = nStepY;
    if (nOffsetX > 0x80)
        nOffsetX -= 0x100;
    if (nOffsetY > 0x80)
        nOffsetY -= 0x100;
    *pX = nX + nOffsetX;
    *pY = nY + nOffsetY;
}
static __forceinline void Revive(Unit* pPlayer, int nLife)
{
    if (nLife && pPlayer->mode == 0x11)
    {
        pPlayer->flags &= ~0x40u;
        if (STATLIST_DeactivateTemporaryStates(reinterpret_cast<D2UnitStrc*>(pPlayer), 5))
        {
            // non-original: the callee never reads nMode and the call does not set it; its value is not known.
            sub_00000001400CB3B0(reinterpret_cast<D2UnitStrc*>(pPlayer), 0);
            sub_00000001400B6300(reinterpret_cast<D2UnitStrc*>(pPlayer), 5);
            UNITSND_UpdateUnitSound(reinterpret_cast<D2UnitStrc*>(pPlayer), 5, 0);
        }
        sub_000000014006C770(reinterpret_cast<D2UnitStrc*>(pPlayer));
    }
}

// The player's life, mana and stamina, where they stand and where they go; brings them back when they were dead.
// 0x00000001400E0F10
void sub_00000001400E0F10(const void* pPacket)
{
    Header_1400E0E30 tHeader;
    sub_00000001400E0E30(pPacket, &tHeader);
    Unit* pPlayer = sub_000000014006B290(g_PlayerIndex);
    if (!pPlayer)
        return;
    const int nLife = tHeader.nA << 8;
    STATLIST_SetUnitStat(pPlayer, 6, nLife, 0);
    STATLIST_SetUnitStat(pPlayer, 8, tHeader.nB << 8, 0);
    STATLIST_SetUnitStat(pPlayer, 10, tHeader.nC << 8, 0);
    unsigned short nToX;
    unsigned short nToY;
    AddSteps(tHeader.nD, tHeader.nE, tHeader.nF, tHeader.nG, &nToX, &nToY);
    sub_00000001400B2F80(pPlayer, tHeader.nD, tHeader.nE, 0, nToX, nToY);
    Revive(pPlayer, nLife);
    sub_00000001400DC810(pPlayer, tHeader.nH + 0x28);
}
