// Non-original minimal unit/path and spawn-config views; the caller's unused third/fourth register slots are observed from its fifth/seventh stack arguments.
struct Game;struct Room;struct Unit{int type;char pad[0x34];void* path;};struct SpawnConfig;
extern SpawnConfig g_0000000141D29910; // 0x0000000141D29910
// Fifth callee slot is genuinely unused: full guarded430A30 overwrites entryRSP+28 viaRBP+70 before any read. Keep ordinary source setup pending owner LTCG map.
int sub_0000000140430A30(Game*,Room*,int,int,int,int,int,SpawnConfig*,unsigned short); // 0x0000000140430A30
inline int X(Unit* unit){switch(unit->type){case 2:case 4:case 5:return *(int*)((char*)unit->path+0x10);default:if(unit->path)return *(unsigned short*)((char*)unit->path+2);return 0;}}
inline int Y(Unit* unit){switch(unit->type){case 2:case 4:case 5:return *(int*)((char*)unit->path+0x14);default:if(unit->path)return *(unsigned short*)((char*)unit->path+6);return 0;}}
// 0x0000000140430EA0
int sub_0000000140430EA0(Game* game,Room* room,int unused3,int unused4,Unit* target,int id,unsigned short flags){int result=0;if(id==340){if(!target)return 0;int x=X(target),y=Y(target);result=sub_0000000140430A30(game,room,x,y,0,340,8,&g_0000000141D29910,flags);}return result;}
