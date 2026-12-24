struct Seed {unsigned low,high;};
struct ItemData {unsigned unknown;Seed seed;char pad0C[0x34];unsigned short format;};
struct Unit {int type;char pad04[0xc];ItemData* data;};
unsigned short sub_000000014022EFB0(Unit*); // 0x000000014022EFB0
inline Seed* GetItemSeed(Unit* item){if(item&&item->type==4&&item->data)return &item->data->seed;return nullptr;}
inline unsigned long long Roll(Seed* s){unsigned long long value=s->high+0x6AC690C5ull*s->low;s->high=unsigned(value>>32);s->low=unsigned(value);return value;}
inline unsigned Limited(Seed* s,int max){if(max<=0)return 0;if(max&(max-1))return unsigned(Roll(s))%max;return unsigned(Roll(s))&(max-1);}
// ITEMMODS_RollItemRange, Codex0065C5E0 with retail64-bit seed helper.
// 0x0000000140283810
int sub_0000000140283810(Unit* item,int min,int max){if(min==max)return min;if(min>max){int temp=max;max=min;min=temp;}int count;if(sub_000000014022EFB0(item)<1)count=max-min;else count=max-min+1;return min+Limited(GetItemSeed(item),count);}
