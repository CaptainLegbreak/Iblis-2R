struct Seed{unsigned low,high;};struct ItemData{unsigned unused;Seed seed;};struct Unit{int type;char pad[12];ItemData*data;};void sub_0000000140273BC0(Unit*,int); // 0x0000000140273BC0
void sub_0000000140254410(Unit*,int,int,unsigned short); // 0x0000000140254410
extern const int g_000000014172D8B8[]; // 0x000000014172D8B8
// Helper layering follows Codex Items.cpp and ItemMods.cpp SetRandomElixirFileIndex.
inline ItemData* GetData(Unit*u){return(u&&u->type==4&&u->data)?u->data:nullptr;}inline Seed* GetSeed(Unit*u){if(auto data=GetData(u))return &data->seed;return nullptr;}inline unsigned long long Roll(Seed*s){unsigned long long value=s->high+0x6ac690c5ull*s->low;s->high=unsigned(value>>32);s->low=unsigned(value);return value;}inline unsigned Random(Seed*s){unsigned long long value=s->high+0x6ac690c5ull*s->low;s->high=unsigned(value>>32);s->low=unsigned(value);return unsigned(value);}
// 0x00000001402D0F40
void sub_00000001402D0F40(Unit*unit){auto value=&g_000000014172D8B8[unsigned(Roll(GetSeed(unit)))%6];sub_0000000140273BC0(unit,*value);int stat;if(*value==9||*value==7)stat=((Random(GetSeed(unit))&3)+1)<<8;else stat=1;sub_0000000140254410(unit,71,stat,0);}
