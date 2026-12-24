// Newly identified complete primary DrlgActivate391 InitializeRoomEx HAS_ROOM block.
// InitRoomGrids is RoomTile1180; real Seed_InitLowSeed uses a meaningful nested seed subobject.
struct Room;
struct Seed{unsigned low,high;};
struct Drlg{char gap0[8];unsigned allocated;char gapc[0x118];unsigned char initialized;};
struct Level{char gap0[0x1C8];Drlg*drlg;};
struct Room{char gap0[8];unsigned initSeed;char gapc[0xC];unsigned long long nearbyCount;char gap20[0x10];Seed seed;char gap38[0x18];unsigned flags;char gap54[0x20];int type;char gap78[0x18];Level*level;};
void sub_0000000140280F00(unsigned char,Room*); // 0x140280F00
void sub_00000001402A1C40(Room*); // 0x1402A1C40
void sub_00000001402B7FA0(unsigned char,Room*); // 0x1402B7FA0
void sub_00000001402A1EE0(unsigned char,Room*); // 0x1402A1EE0
void sub_00000001402B8640(unsigned char,Room*); // 0x1402B8640
void sub_0000000140211F50(Drlg*,Room*); // 0x140211F50
inline void SEED_InitLowSeed(Seed*s,unsigned value){s->low=value;s->high=666;}
inline void InitRoomGrids(unsigned char v,Room*r){SEED_InitLowSeed(&r->seed,r->initSeed);switch(r->type){case 1:sub_00000001402B7FA0(v,r);break;case 2:sub_00000001402A1C40(r);break;}}
inline void AddRoomMapTiles(unsigned char v,Room*r){switch(r->type){case 1:sub_00000001402B8640(v,r);break;case 2:sub_00000001402A1EE0(v,r);break;}r->flags|=0x100000;}
// 0x14027FA30
void DRLGACTIVATE_CreateRoom(unsigned char v,Room*r){auto drlg=r->level->drlg;if(!r->nearbyCount)sub_0000000140280F00(v,r);InitRoomGrids(v,r);AddRoomMapTiles(v,r);sub_0000000140211F50(drlg,r);++drlg->initialized;++drlg->allocated;}
