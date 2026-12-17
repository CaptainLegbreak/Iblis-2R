#include "D2Assert.h"
#include <string.h>
struct Record_14006CAE0{char aData[0x1fc];};
Record_14006CAE0*sub_000000014006CAE0(unsigned char,int); // 0x000000014006CAE0
struct Linked_14006CB50{char aData[0x128];};
Linked_14006CB50*sub_000000014006CB50(unsigned char,int); // 0x000000014006CB50
struct D2DataTablesStrc{char prefix[0x2d0];int nStatesTxtRecordCount;};
struct D2DataTablesSlotStrc{D2DataTablesStrc*pDataTables;void*pUnused;};
extern D2DataTablesSlotStrc g_0000000141E14C40[4]; // 0x0000000141E14C40
struct StatList{char prefix[0x1c];int flags;char gap20[0xb10];unsigned states[5];};
struct MonsterData{char prefix[0x1a];unsigned char unique;};
struct Unit{unsigned type;int classId;unsigned guid,mode;MonsterData*monster;char gap18[0x70];StatList*stats;char gap90[0x94];unsigned flags,flags2;char gap12c[0x91];unsigned char version;};
__forceinline bool State(Unit*u,unsigned state){if(!u)return false;switch(u->type){case 0:case 1:case 3:break;default:return false;}auto version=u->version;D2_ASSERT(version>=1&&version<=3);return g_0000000141E14C40[version].pDataTables->nStatesTxtRecordCount>(int)state&&u->stats&&u->stats->flags<0&&(u->stats->states[state>>5]&(1u<<(state&31)));}
inline unsigned char Version(Unit*u){auto version=u->version;D2_ASSERT(version>=1&&version<=3);return version;}
inline unsigned Flags(Record_14006CAE0*record){unsigned flags;memcpy(&flags,record->aData+0x3c,4);return flags;}
inline int Dead(Unit*u){if(!u||(u->flags&0x10000))return true;switch(u->type){case 0:return u->mode==0||u->mode==17;case 1:return u->mode==0||u->mode==12;default:return(u->flags2&0x4000000)!=0;}}
inline int Walk(Linked_14006CB50*record){return (unsigned char)record->aData[0xf0]&4;}
// non-original: explicit data-bearing stat and monster prefix views follow native fields; table record byte arrays retain canonical definitions.
// 0x0000000140284120
bool sub_0000000140284120(Unit*u,bool checkState,bool excludeUnique,bool excludeBoss,bool requireSwitch){if(!u||u->type!=1)return false;if(checkState&&State(u,143))return false;if(State(u,54))return false;auto version=Version(u);auto classId=u->classId;auto record=sub_000000014006CAE0(version,classId);if(!record)return false;auto linked=sub_000000014006CB50(version,classId);if(!linked)return false;if(!Walk(linked))return false;if(excludeBoss&&(Flags(record)&0x40))return false;if(requireSwitch&&!(Flags(record)&0x10000))return false;if(!(u->flags&4)&&!Dead(u))return false;if(excludeUnique&&u->type==1&&u->monster&&(u->monster->unique&10))return false;return true;}
