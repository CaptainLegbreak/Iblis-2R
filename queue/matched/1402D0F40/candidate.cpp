struct Seed{unsigned low,high;};struct ItemData{unsigned unused;Seed seed;};struct Unit{int type;char pad[12];ItemData*data;};
void sub_0000000140273BC0(Unit*,int); // 0x0000000140273BC0
void sub_0000000140254410(Unit*,int,int,unsigned short); // 0x0000000140254410
extern const int g_000000014172D8B8[]; // 0x000000014172D8B8
// Actual inline nullable seed accessor expanded to retain the nested data-null test.
inline Seed* GetSeed(Unit*u){if(!u||u->type!=4)return nullptr;if(auto data=u->data)return &data->seed;return nullptr;}
inline unsigned long long Roll(Seed*s){unsigned long long value=s->high+0x6ac690c5ull*s->low;s->high=unsigned(value>>32);s->low=unsigned(value);return value;}
// Actual unpaired source uses a power-of-two limited-roll helper.
inline unsigned PowerOfTwoRoll(Seed*s,unsigned limit){return unsigned(Roll(s))&(limit-1);}
// Actual supported unpaired1403D3480/CodexItemMods1678 source row reference and separate branches.
// 0x1402D0F40
void sub_00000001402D0F40(Unit*unit){const int&row=g_000000014172D8B8[unsigned(Roll(GetSeed(unit)))%6];sub_0000000140273BC0(unit,row);int stat;if(row==9){stat=PowerOfTwoRoll(GetSeed(unit),4);++stat;stat<<=8;}else if(row==7){stat=PowerOfTwoRoll(GetSeed(unit),4);++stat;stat<<=8;}else stat=1;sub_0000000140254410(unit,71,stat,0);}
