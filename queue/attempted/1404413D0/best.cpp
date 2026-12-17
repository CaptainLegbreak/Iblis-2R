// Non-original unit/monster-record and32B table record prefixes.
struct Record{char pad[0x52];short id;};struct MonsterData{Record* record;};struct Unit{int type;char pad[0xc];MonsterData* data;};struct Row{char data[32];};
extern Row g_0000000141D2ACD0[]; // 0x0000000141D2ACD0
extern Row g_0000000141D29950[]; // 0x0000000141D29950
bool sub_0000000140284120(Unit*,int,int,bool,bool); // 0x0000000140284120
inline Record* Base(Unit* unit){if(unit&&unit->type==1&&unit->data)return unit->data->record;return nullptr;}
inline int Allowed(Unit* unit,int mode){if((unsigned)(mode-10)>2)return 1;return sub_0000000140284120(unit,0,0,true,true);}
// Non-original named selector phase keeps the requested mode and selected override distinct.
inline int SelectOverride(Unit* unit,int mode){if(Allowed(unit,mode))return mode;return 0;}
// 0x00000001404413D0
Row* sub_00000001404413D0(Unit* unit,int mode){auto base=Base(unit);int selected=SelectOverride(unit,mode);if(selected)return g_0000000141D2ACD0+selected;short id=base->id;if(id<0||(unsigned short)id>=155)return g_0000000141D29950;return g_0000000141D29950+id;}
