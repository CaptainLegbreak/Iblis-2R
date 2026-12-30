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
inline int UnitGetType(Unit* p) { return p ? p->dwUnitType : 6; }
inline bool IsMonster(Unit* const& p) { return p && p->dwUnitType == 1;  }
inline MonsterData_1403AD9A0* UnitGetMonsterData(Unit* const& p) { if (p && 1 == p->dwUnitType) return p->pMonsterData; return 0; }
inline int MonsterTestSummonerFlag(Unit* p, unsigned short nFlag) { MonsterData_1403AD9A0* t = UnitGetMonsterData(p); if (!t) return 0; if (t->nFlags & nFlag) return 1; return 0; }
inline int MonsterUniqueTestFlag(Unit* p, unsigned short nFlag) { MonsterData_1403AD9A0* t = UnitGetMonsterData(p); if (!t) return 0; if (t->nTitle & nFlag) return 1; return 0; }
inline const unsigned char* GetName(Unit* p) { MonsterData_1403AD9A0* t = UnitGetMonsterData(p); return t ? t->aName : nullptr; }
inline unsigned short GetBoss(Unit* p) { MonsterData_1403AD9A0* t = UnitGetMonsterData(p); if (!t) return 0; return t->nBoss; }
inline unsigned short GetTitle(Unit* p) { MonsterData_1403AD9A0* t = UnitGetMonsterData(p); if (!t) return 0; return t->nTitle; }
struct NameRange_1403AD9A0
{
    const char* pData;
    unsigned long long nSize;
    NameRange_1403AD9A0() : pData(nullptr), nSize(0) {}
    NameRange_1403AD9A0(const char* p, unsigned long long n) : pData(p), nSize(n) {}
};
inline void SendName(Target_140313930* pClient, int nUnitId, unsigned char nKind, unsigned short nFirst, unsigned short nSecond, unsigned short nThird, unsigned short nFourth, const NameRange_1403AD9A0& tName)
{
    Packet_1403AD9A0 tPacket;
    tPacket.nCommand = 0x57;
    tPacket.nUnitId = nUnitId;
    tPacket.nKind = nKind;
    tPacket.nFirst = nFirst;
    tPacket.nSecond = nSecond;
    tPacket.nThird = nThird;
    tPacket.nFourth = nFourth;
    if (tName.nSize <= 0x10)
    {
        tPacket.nName = static_cast<unsigned char>(tName.nSize);
        memcpy(tPacket.aName, tName.pData, tPacket.nName);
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

inline unsigned short W(const unsigned char* p) { const unsigned short n = p[0]; return (unsigned short)(n | (p[1] << 8)); }

struct Name3 { unsigned char a[9]; };
// Tells a client the name of a boss or of another monster that has one.
// 0x00000001403AD9A0
void sub_00000001403AD9A0(Unit* pUnit, Target_140313930* pClient)
{
    Unit*& l_pUnit = pUnit;
    int nKind = 0;
    unsigned short nFourth = 0, nThird = 0, nSecond = 0, nFirst = 0;
    NameRange_1403AD9A0 tName;
    if (MonsterTestSummonerFlag(l_pUnit, 1))
    {
        const unsigned char* pName = GetName(l_pUnit);
        if (pName)
        {
            nKind = 1;
            nFirst = GetBoss(l_pUnit);
            nSecond = W(pName);
            nThird = pName[2];
            nFourth = (unsigned short)MonsterUniqueTestFlag(l_pUnit, 4);
        }
    }
    else if (MonsterTestSummonerFlag(l_pUnit, 8))
    {
        if (const unsigned char* pName = GetName(l_pUnit))
        {
            nKind = 2;
            nFirst = GetBoss(l_pUnit);
            nSecond = GetTitle(l_pUnit);
            tName = NameRange_1403AD9A0(reinterpret_cast<const char*>(pName), 9);
        }
    }
    if (nKind != 0)
        SendName(pClient, l_pUnit->dwUnitId, nKind, nFirst, nSecond, nThird, nFourth, tName);
}
