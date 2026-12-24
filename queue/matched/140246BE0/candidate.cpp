struct Entry_14020EC20 {char p0[0x1C];int state;int id;};
struct Unit_14020EC20 {int type,classId;unsigned id;char pC[0x1B1];unsigned char version;};
Entry_14020EC20* sub_000000014020EC20(Unit_14020EC20*,int); // 0x000000014020EC20
Entry_14020EC20* sub_000000014020D7D0(unsigned,unsigned,int,unsigned); // 0x000000014020D7D0
// iblis: differs Typed live stat-list prefix of the returned allocation; this caller observes state1C/id20.
void sub_000000014020DFF0(Unit_14020EC20*,Entry_14020EC20*,int); // 0x000000014020DFF0
// iblis: differs Typed unit/stat-list prefixes model this caller's live fields, same pointer ABI as canonical declarations.
void sub_000000014020D2B0(unsigned char,void*); // 0x000000014020D2B0
struct List;
void STATLIST_FreeStatList(unsigned char v,List*self);   // 0x000000014020D610
// 0x0000000140246BE0
Entry_14020EC20* sub_0000000140246BE0(Unit_14020EC20* unit,int id,int enable){auto entry=sub_000000014020EC20(unit,id);if(enable){if(!entry){int type;unsigned guid;if(!unit){guid=~0U;type=6;}else{guid=unit->id;type=unit->type;}entry=sub_000000014020D7D0(0,0,type,guid);if(entry)entry->id=id;sub_000000014020DFF0(unit,entry,1);}return entry;}if(entry){unsigned char version;if(!unit){sub_000000014020D2B0(0,entry);version=0;}else{sub_000000014020D2B0(unit->version,entry);version=unit->version;}if(entry->state>=0)STATLIST_FreeStatList(version, (List*)entry);}return 0;}





