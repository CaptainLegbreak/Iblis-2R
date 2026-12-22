#include "D2Assert.h"
struct RefCount_14027D6D0;
struct State_14033C900{char pad0[0x1C];int state;char pad20[0xB28];unsigned int flags;};
struct Unit_14027D6D0{unsigned int type;int pad4;int id;char padC[0x7C];State_14033C900*state;void*pDefault;void*pObject;RefCount_14027D6D0*pRep;char padA8[0x115];unsigned char version;};
struct Unit;
void*GetPlayerData(Unit*); // 0x000000014027D6D0
struct D2DataTablesStrc{char pad0[0x2D0];int count;};
struct D2DataTablesSlotStrc{D2DataTablesStrc*pDataTables;void*pUnused;};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x0000000141E14C40
struct Relation_33C780{int id;int pad4;bool first,second;char padA[6];Relation_33C780*next;};
struct Data_33C780{unsigned int tag;char pad4[0x44];int ownerId;char pad4C[0x1C];Relation_33C780*relations;};
inline int Owner_33C780(const Data_33C780*p){if(!p)return -1;if(p->tag!=0x1020304)return -1;return p->ownerId;}

// Whether the actor may use the mode on the target, by the relation the actor holds for it; the first argument is not used.
// 0x000000014033C900
int sub_000000014033C900(void*,Unit_14027D6D0*actor,Unit_14027D6D0*target,int mode){if(!target)return 1;switch(target->type){case 0:case 1:case 3:break;default:return 1;}auto version=target->version;D2_ASSERT(version>=1&&version<=3);if(g_aDataTables[version].pDataTables->count<=209)return 1;auto state=target->state;if(!state||state->state>=0||!(state->flags&0x20000))return 1;auto data=(Data_33C780*)GetPlayerData(reinterpret_cast<Unit*>(target));int owner=Owner_33C780(data);int actorId=-1;if(actor)actorId=actor->id;if(owner!=actorId)return 1;int id=target->id;auto actorData=(Data_33C780*)GetPlayerData(reinterpret_cast<Unit*>(actor));auto relation=actorData->relations;while(relation&&relation->id!=id)relation=relation->next;if(!relation)return 2;
    if (mode == 2)
    {
        if (relation->first)
            return 3;
    }
    else if (mode == 1)
    {
        if (!relation->first)
            return 3;
    }
    return !relation->second ? 4 : 0;
}
