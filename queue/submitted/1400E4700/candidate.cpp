#include "D2Assert.h"
struct D2UnitStrc;
struct Unit
{
    char pad000[0x124];
    unsigned int flags;                     // 0x124
    unsigned int secondaryFlags;                    // 0x128
};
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
struct Packet_1400E4700
{
    unsigned char nId;                      // 0x00
    unsigned char nType;                    // 0x01
    unsigned short nClass;                  // 0x02
    int nOwnerId;                           // 0x04
    int nUnitId;                            // 0x08
    unsigned short nLife;                   // 0x0C
    int nSeed;                              // 0x10
    unsigned short nName;                   // 0x14
};
struct sub_0000000140C6D100_Link
{
    char _unk0x00[0x4];
    int nType;                              // 0x04
    unsigned int dwUnitId;                  // 0x08
    unsigned int dwOwnerId;                 // 0x0C
    char _unk0x10[0x14];
    int nSeed;                              // 0x24
    unsigned short nName;                   // 0x28
    unsigned short nLife;                   // 0x2A
};
struct Look_1400E4700
{
    unsigned short nName;                   // 0x00
    int nSeed;                              // 0x04
    int* pUnk;
};
void sub_00000001400F57C0(unsigned int dwUnitId);   // 0x00000001400F57C0
void sub_00000001400F5830(unsigned int dwUnitId, int n5, int b2, unsigned short w3);   // 0x00000001400F5830
sub_0000000140C6D100_Link* sub_00000001400F5790(unsigned int dwUnitId);   // 0x00000001400F5790
void sub_00000001400BCF30(Unit* pUnit, const Look_1400E4700* pLook, int nLife);   // 0x00000001400BCF30
void sub_000000014006C770(D2UnitStrc* pUnit);   // 0x000000014006C770
void MONSTER_SetMonsterLight(Unit* pUnit);   // 0x00000001400B64D0
int STATLIST_DeactivateTemporaryStates(D2UnitStrc* pUnit, int nUnused);   // 0x000000014006C1A0

// Links a pet to its owner and, for a hireling, gives its unit its looks.
// 0x00000001400E4700
void sub_00000001400E4700(const Packet_1400E4700* pPacket)
{
    const int nType = pPacket->nType;
    const unsigned int nUnitId = pPacket->nUnitId;
    const int nOwnerId = pPacket->nOwnerId;
    const int nClass = pPacket->nClass;
    const int nLife = pPacket->nLife;
    const int nSeed = pPacket->nSeed;
    const unsigned short nName = pPacket->nName;
    if (nType == 7)
        sub_00000001400F57C0(nUnitId);
    sub_00000001400F5830(nUnitId, nOwnerId, nType, nClass);
    sub_0000000140C6D100_Link* pLink = sub_00000001400F5790(nUnitId);
    D2_ASSERT(pLink);
    pLink->dwUnitId = nUnitId;
    pLink->dwOwnerId = nOwnerId;
    pLink->nType = nType;
    pLink->nLife = nLife;
    pLink->nSeed = nSeed;
    pLink->nName = nName;
    if (nType == 7)
    {
        Look_1400E4700 tLook;
        tLook.nSeed = nSeed;
        tLook.nName = nName;
        Unit* pUnit = CLIENT_FindUnit(nUnitId, 1);
        if (pUnit)
        {
            sub_00000001400BCF30(pUnit, &tLook, nLife);
            sub_000000014006C770(reinterpret_cast<D2UnitStrc*>(pUnit));
            pUnit->secondaryFlags &= ~0x40000;
            pUnit->flags &= ~0x20;
            MONSTER_SetMonsterLight(pUnit);
            STATLIST_DeactivateTemporaryStates(reinterpret_cast<D2UnitStrc*>(pUnit), 1);
        }
    }
}
