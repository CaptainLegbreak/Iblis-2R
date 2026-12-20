// Newly identified complete primary DrlgActivate391 InitializeRoomEx HAS_ROOM block.
// InitRoomGrids is RoomTile1180; real Seed_InitLowSeed uses a meaningful nested seed subobject.
struct Room;
struct Seed{unsigned low,high;};
struct Drlg{char gap0[8];unsigned allocated;char gapc[0x118];unsigned char initialized;};
struct Level{char gap0[0x1C8];Drlg*drlg;};
struct Room{char gap0[8];unsigned initSeed;char gapc[0xC];unsigned long long nearbyCount;char gap20[0x10];Seed seed;char gap38[0x18];unsigned flags;char gap54[0x20];int type;char gap78[0x18];Level*level;};
void sub_00000001402CA3E0(unsigned char,Room*); // 0x1402CA3E0
void sub_00000001402E9A50(Room*); // 0x1402E9A50
void sub_0000000140300B90(unsigned char,Room*); // 0x140300B90
void sub_00000001402E9CF0(unsigned char,Room*); // 0x1402E9CF0
void sub_0000000140301230(unsigned char,Room*); // 0x140301230
void sub_0000000140258E00(Drlg*,Room*); // 0x140258E00
inline void SEED_InitLowSeed(Seed*s,unsigned value){s->low=value;s->high=666;}
inline void InitRoomGrids(unsigned char v,Room*r){SEED_InitLowSeed(&r->seed,r->initSeed);switch(r->type){case 1:sub_0000000140300B90(v,r);break;case 2:sub_00000001402E9A50(r);break;}}
inline void AddRoomMapTiles(unsigned char v,Room*r){switch(r->type){case 1:sub_0000000140301230(v,r);break;case 2:sub_00000001402E9CF0(v,r);break;}r->flags|=0x100000;}
// 0x1402C8F10
void DRLGACTIVATE_CreateRoom(unsigned char v,Room*r){auto drlg=r->level->drlg;if(!r->nearbyCount)sub_00000001402CA3E0(v,r);InitRoomGrids(v,r);AddRoomMapTiles(v,r);sub_0000000140258E00(drlg,r);++drlg->initialized;++drlg->allocated;}
