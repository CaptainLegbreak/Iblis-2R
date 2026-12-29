#include <string.h>
struct StringRange_140313930
{
    const char* pBegin;
    const char* pEnd;
};
struct IEventSink_140313930
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Send(int nTarget, StringRange_140313930* pName);   // 0x28
};
extern char g_0000000141915830[];   // 0x0000000141915830
struct Target_140313930
{
    int nId;                            // 0x00
};
void sub_00000001403147B0(Target_140313930* pTarget);   // 0x00000001403147B0

#pragma pack(push, 1)
struct Packet_1403AD9A0
{
    unsigned char nCommand;             // 0x00
    int nUnitId;                        // 0x01
    unsigned char nKind;                // 0x05
    unsigned short nFirst;              // 0x06
    unsigned short nSecond;             // 0x08
    unsigned short nThird;              // 0x0A
    unsigned short nFourth;             // 0x0C
    unsigned char nName;                // 0x0E
    char aName[0x10];                   // 0x0F
};
#pragma pack(pop)
struct MonsterData_1403AD9A0
{
    char pad00[0x18];
    unsigned short nBoss;               // 0x18
    unsigned short nTitle;              // 0x1A
    char pad1C[4];
    unsigned char aName[0x50];          // 0x20
    unsigned char nFlags;               // 0x70
};
struct Unit
{
    int dwUnitType;                     // 0x00
    int dwClassId;                      // 0x04
    int dwUnitId;                       // 0x08
    int dwAnimMode;                     // 0x0C
    MonsterData_1403AD9A0* pMonsterData;       // 0x10
};
inline unsigned char* GetBossName(Unit* p) { return p && p->dwUnitType == 1 && p->pMonsterData && (p->pMonsterData->nFlags & 1) ? p->pMonsterData->aName : nullptr; }
inline const char* GetTitle(Unit* p) { return p && p->dwUnitType == 1 && p->pMonsterData && (p->pMonsterData->nFlags & 8) ? reinterpret_cast<const char*>(p->pMonsterData->aName) : nullptr; }

// Tells a client the name of a boss or of another monster that has one.
// 0x00000001403AD9A0
void sub_00000001403AD9A0(Unit* pUnit, Target_140313930* pClient)
{
    unsigned short nSecond, nThird = 0, nFourth = 0, nFirst;
    unsigned char nKind;
    const char* pName = nullptr;
    unsigned long long nName = 0;
    if (const unsigned char* pBoss = GetBossName(pUnit))
    {
        nFirst = pUnit->pMonsterData->nBoss;
        nSecond = pBoss[0] | pBoss[1] << 8;
        nThird = pBoss[2];
        nKind = 1;
        if (pUnit->pMonsterData->nTitle & 4)
            nFourth = 1;
    }
    else
    {
        pName = GetTitle(pUnit);
        if (!pName)
            return;
        nFirst = pUnit->dwUnitType == 1 ? pUnit->pMonsterData->nBoss : 0;
        nSecond = pUnit->pMonsterData->nTitle;
        nName = 9;
        nKind = 2;
    }
    Packet_1403AD9A0 tPacket;
    tPacket.nCommand = 0x57;
    tPacket.nUnitId = pUnit->dwUnitId;
    tPacket.nKind = nKind;
    tPacket.nFirst = nFirst;
    tPacket.nSecond = nSecond;
    tPacket.nThird = nThird;
    tPacket.nFourth = nFourth;
    if (nName <= 0x10)
    {
        tPacket.nName = static_cast<unsigned char>(nName);
        memcpy(tPacket.aName, pName, tPacket.nName);
    }
    else
        tPacket.nName = 0;
    if (pClient)
    {
        sub_00000001403147B0(pClient);
        StringRange_140313930 tRange = { (const char*)&tPacket, (const char*)(&tPacket + 1) };
        reinterpret_cast<IEventSink_140313930*>(g_0000000141915830)->Send(pClient->nId, &tRange);
    }
}
