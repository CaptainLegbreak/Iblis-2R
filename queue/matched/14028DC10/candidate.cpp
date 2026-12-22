struct Entry_140254A60 {char p0[0x1C];int state;int id;};
struct Unit_140254A60 {int type,classId;unsigned id;char pC[0x1B1];unsigned char version;};
Entry_140254A60* sub_0000000140254A60(Unit_140254A60*,int); // 0x0000000140254A60
Entry_140254A60* sub_0000000140253420(unsigned,unsigned,int,unsigned); // 0x0000000140253420
// iblis: differs Typed live stat-list prefix of the returned allocation; this caller observes state1C/id20.
void sub_0000000140253E30(Unit_140254A60*,Entry_140254A60*,int); // 0x0000000140253E30
// iblis: differs Typed unit/stat-list prefixes model this caller's live fields, same pointer ABI as canonical declarations.
void sub_0000000140252850(unsigned char,void*); // 0x0000000140252850
struct sub_00000001402533C0_Data;
void STATLIST_FreeStatList(unsigned char,sub_00000001402533C0_Data*); // 0x0000000140253270
// 0x000000014028DC10
Entry_140254A60* sub_000000014028DC10(Unit_140254A60* unit,int id,int enable){auto entry=sub_0000000140254A60(unit,id);if(enable){if(!entry){int type;unsigned guid;if(!unit){guid=~0U;type=6;}else{guid=unit->id;type=unit->type;}entry=sub_0000000140253420(0,0,type,guid);if(entry)entry->id=id;sub_0000000140253E30(unit,entry,1);}return entry;}if(entry){unsigned char version;if(!unit){sub_0000000140252850(0,entry);version=0;}else{sub_0000000140252850(unit->version,entry);version=unit->version;}if(entry->state>=0)STATLIST_FreeStatList(version,(sub_00000001402533C0_Data*)entry);}return 0;}





