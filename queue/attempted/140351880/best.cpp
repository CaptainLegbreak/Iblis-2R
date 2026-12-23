#include "D2Assert.h"
#include <string.h>
#include <intrin.h>

struct D2UnitStrc;
struct D2SkillStrc;
struct Game_140351880
{
    char pad000[0x106];
    unsigned char nVersion;                 // 0x106
};
struct D2DataTablesStrc
{
    char pad0000[0x11F0];
    int nSkillCount;                        // 0x11F0
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;
    void* pUnused;
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40

#pragma pack(push, 1)
struct Packet3C
{
    unsigned char nPacketId;                // 0x00
    int nSkill;                    // 0x01
    int nOwnerGUID;                         // 0x05
};
#pragma pack(pop)

D2SkillStrc* sub_000000014028FAC0(D2UnitStrc* pUnit, int nSkillId, int nOwnerGUID);   // 0x000000014028FAC0
bool sub_0000000140291B00(D2UnitStrc* pUnit, D2SkillStrc* pSkill);   // 0x0000000140291B00
int sub_00000001403B3CE0(D2UnitStrc* pUnit, bool bLeft, int nSkillId);   // 0x00000001403B3CE0
void sub_00000001403B3D90(D2UnitStrc* pUnit, int bLeft, int nSkillId, int nOwnerGUID);   // 0x00000001403B3D90
void sub_0000000140283FB0(D2UnitStrc* pUnit);   // 0x0000000140283FB0
void sub_0000000140284040(D2UnitStrc* pUnit);   // 0x0000000140284040

inline int GetSkillCount(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables->nSkillCount;
}

// D2GAME_PACKETCALLBACK_Rcv0x3C_SelectSkill (Iblis-Codex 0x0054BE70, Source/D2Game/PLAYER/PlrMsg.cpp).
// 0x0000000140351880
int sub_0000000140351880(Game_140351880* pGame, D2UnitStrc* pUnit, const void* pPacket, int nSize)
{
    D2_ASSERT(nSize == sizeof(Packet3C));
    unsigned char aPacket[9]; memcpy(aPacket, pPacket, 9); _ReadWriteBarrier(); const Packet3C& tPacket = *(const Packet3C*)aPacket;
    const bool bLeft = (tPacket.nSkill & 0x80000000) != 0;
    const int nSkillId = tPacket.nSkill & 0x7FFFFFFF;
    if (nSkillId >= GetSkillCount(pGame->nVersion))
        return 1;
    if (!sub_0000000140291B00(pUnit, sub_000000014028FAC0(pUnit, nSkillId, tPacket.nOwnerGUID)))
        return 1;
    if (!sub_00000001403B3CE0(pUnit, bLeft, nSkillId))
        return 1;
    sub_00000001403B3D90(pUnit, bLeft, nSkillId, tPacket.nOwnerGUID);
    if (bLeft)
        sub_0000000140284040(pUnit);
    else
        sub_0000000140283FB0(pUnit);
    return 0;
}
