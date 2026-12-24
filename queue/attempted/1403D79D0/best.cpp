#include "D2Assert.h"
struct Monster {char pad[0x20];unsigned char mods[9];};
struct Unit {int type;char pad4[12];Monster* monster;char pad18[0x1a5];unsigned char version;};
struct Mod {char pad[7];unsigned char transfer;char tail[24];};
struct Tables {char pad[0x1468];Mod* records;unsigned long long count;};
struct D2DataTablesSlotStrc {Tables* pDataTables;void* pUnused;};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x0000000141D259C0
// iblis: differs typed mon-UMod records at1468/1470.
inline unsigned char* Mods(Unit* u){Monster* data=nullptr;if(u&&u->type==1)data=u->monster;if(!data)return nullptr;return data->mods;}
inline int Count(unsigned char* mods){for(int i=0;i<9;++i)if(!mods[i])return i;return 9;}
inline Mod* Record(Unit* u,unsigned char id){D2_ASSERT(u&&u->version>=1&&u->version<=3);auto table=g_aDataTables[u->version].pDataTables;if(id<table->count)return &table->records[id];return nullptr;}
// Adapted from Codex MONSTERUNIQUE_TransferUMods005A0930; D2R always appends and optionally excludes mod30.
// 0x00000001403D79D0
void sub_00000001403D79D0(Unit* owner,Unit* minion,int,bool allow30){auto source=Mods(owner);auto dest=Mods(minion);if(!source||!dest)return;int index=Count(dest);dest+=index;while(index<9){auto id=*source;if(!id)break;auto r=Record(owner,id);if(!r)break;if(r->transfer&&(allow30||id!=30))*dest++=id;++source;++index;}}
