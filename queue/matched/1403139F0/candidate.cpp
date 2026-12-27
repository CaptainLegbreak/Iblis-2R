#include "D2Assert.h"
// The body of a function this one calls: the release was linked with it known, so its registers are known too.
namespace Known_1403330E0
{

struct Unit;
struct D2UnitStrc {
    int dwUnitType;
    unsigned classId;
    unsigned dwUnitId;
};
struct PlayerIdentity {
    unsigned tag;
    unsigned char reserved[0x44];
    unsigned id;
};
struct PartyMember_1403330E0 {
    unsigned id;
    PartyMember_1403330E0* next;
};
struct Party {
    unsigned short id;
    PartyMember_1403330E0* members;
    Party* next;
};
struct Parties {
    unsigned char reserved[8];
    Party* first;
};
struct PartyContext {
    unsigned char reserved[0x5660];
    Parties* parties;
};
void* GetPlayerData(Unit*); // 0x140236970

// 0x00000001403330E0
static __declspec(noinline) unsigned short sub_00000001403330E0(void* context, D2UnitStrc* player)
{
    unsigned id = ~0u;
    if (player) id = player->dwUnitId;
    PlayerIdentity* identity = static_cast<PlayerIdentity*>(GetPlayerData(reinterpret_cast<Unit*>(player)));
    if (identity) {
        id = ~0u;
        if (identity->tag == 0x01020304) id = identity->id;
    }
    D2_ASSERT(player && player->dwUnitType == 0);
    D2_ASSERT(context);
    Parties* parties = static_cast<PartyContext*>(context)->parties;
    if (parties) {
        for (Party* party = parties->first; party; party = party->next) {
            for (PartyMember_1403330E0* member = party->members; member; member = member->next) {
                if (member->id == id)
                    return party->id;
            }
        }
    }
    return 0xffff;
}

template<class A0, class A1> __forceinline unsigned short Call(A0&& a0, A1&& a1)
{
    return sub_00000001403330E0((void*)a0, (D2UnitStrc*)a1);
}
}
// The Debug build's source for this function (Iblis-2R-Debug 0x140C7AB40) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.

namespace dbg_1409F3D30 {
#define BC_ASSERT(...) ((void)0)
struct UNIT
{
    char _unk0x00[0x8];
    int dwUnitId;                           // +0x08
};

#define DebugTrace(...) ((void)0)

static __forceinline int UnitGetIdEx(UNIT* hUnit, const char* szFile, int nLine)
{
    if (!hUnit)
    {
        DebugTrace("Invalid unit in UnitGetIdEx() called from FILE:%s  LINE:%d", szFile, nLine);
    BC_ASSERT(hUnit);
        return -1;
    }
    return hUnit->dwUnitId;
}
#undef BC_ASSERT
#undef DebugTrace
}
namespace dbg_1409F3CD0 {
#define BC_ASSERT(...) ((void)0)
struct UNIT
{
    int dwUnitType;                          // +0x00
};

static __forceinline int UnitGetType(UNIT* hUnit)
{
    BC_ASSERT(hUnit);
    if (!hUnit)
        return 6;
    return hUnit->dwUnitType;
}
#undef BC_ASSERT
}
namespace dbg_140C9CF50 {
#define BC_ASSERT(...) ((void)0)
struct D2GameStrc;
struct UNIT
{
    char pad0x00[0xD8];
    D2GameStrc* pGame;   // +0xD8
};

static __forceinline D2GameStrc* SUNIT_GetGameFromUnit(UNIT* hUnit)
{
    BC_ASSERT(hUnit);
    UNIT* pUnit = hUnit;
    return pUnit->pGame;
}
#undef BC_ASSERT
}
namespace dbg_140C9E490 {
struct D2GameStrc;
struct Object_140D87620_3;
struct UNIT;

static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }
static __forceinline D2GameStrc* SUNIT_GetGameFromUnit(UNIT* a0) { return (D2GameStrc*)dbg_140C9CF50::SUNIT_GetGameFromUnit((dbg_140C9CF50::UNIT*)a0); }
struct D2UnitStrc;
static __forceinline unsigned short Ask_sub_00000001403330E0(void* a0, D2UnitStrc* a1) { return (unsigned short)::Known_1403330E0::Call(a0, a1); }
static __forceinline unsigned short Call_sub_00000001403330E0(Object_140D87620_3* a0, UNIT* a1) { return (unsigned short)Ask_sub_00000001403330E0((void*)a0, (D2UnitStrc*)a1); }

static __forceinline unsigned short sub_0000000140C9E490(void* pArg1)
{
    if (pArg1)
    {
        void* pLocal1 = SUNIT_GetGameFromUnit((UNIT*)pArg1);
        if (pLocal1 && !UnitGetType((UNIT*)pArg1))
        {
            return Call_sub_00000001403330E0((Object_140D87620_3*)pLocal1, (UNIT*)pArg1);
        }
    }
    return 0xFFFF;
}

}
struct UNIT;
struct D2GameStrc;
#pragma pack(push, 1)
struct D2GSPacketSrv8D
{
    unsigned char nHeader;                  // 0x00
    int dwPlayerGUID;                       // 0x01
    unsigned short nPartyGUID;              // 0x05
};
#pragma pack(pop)

static __forceinline int UnitGetIdEx(UNIT* a0, char const* a1, int a2) { return dbg_1409F3D30::UnitGetIdEx((dbg_1409F3D30::UNIT*)a0, (const char*)a1, a2); }
static __forceinline unsigned short sub_0000000140C9E490(void* a0) { return (unsigned short)dbg_140C9E490::sub_0000000140C9E490((void*)a0); }
void sub_0000000140C7E570(D2GameStrc* ptGame, UNIT* hUnit, void const* pPacket);   // 0x0000000140313990
// iblis: differs the debug build's source gives it this prototype
void sub_000000014032D800(void* pGame, void (*pfCallback)(), void* pArg);   // 0x000000014032D800
// iblis: differs the debug build's source gives it this prototype

// 0x00000001403139F0
void sub_00000001403139F0(D2GameStrc* ptGame, UNIT* hPlayer)
{
    D2GSPacketSrv8D packet8D;
    packet8D.nHeader = 0x8D;
    packet8D.dwPlayerGUID = UnitGetIdEx(hPlayer, "D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Game\\src\\Game\\SCmd.cpp", 0xD6F);
    packet8D.nPartyGUID = sub_0000000140C9E490(hPlayer);
    sub_000000014032D800(ptGame, (void (*)())sub_0000000140C7E570, &packet8D);
}
