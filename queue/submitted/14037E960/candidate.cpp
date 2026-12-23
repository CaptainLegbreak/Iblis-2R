#include "D2Assert.h"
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
struct PartyMember_14037E960 {
    unsigned id;
    PartyMember_14037E960* next;
};
struct Party {
    unsigned short id;
    PartyMember_14037E960* members;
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
void* GetPlayerData(Unit*); // 0x14027D6D0

// 0x000000014037E960
unsigned short sub_000000014037E960(void* context, D2UnitStrc* player)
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
            for (PartyMember_14037E960* member = party->members; member; member = member->next) {
                if (member->id == id)
                    return party->id;
            }
        }
    }
    return 0xffff;
}

