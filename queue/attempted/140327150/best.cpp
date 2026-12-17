// Non-original partial item-generation eligibility record; canonical64-bit seed recurrence.
struct Seed{unsigned low,high;};struct Record{char pad10c[0x10c];unsigned char rarity,minLevel;char p[0x20];short type;char p2[0xa];unsigned char disabled;char p3[8];unsigned char eligible;};
unsigned char sub_00000001402593D0(unsigned char,int); // 0x00000001402593D0
// Actual seed Random/Limited source shape from verified4AE670, including per-branch calls and signed maximum guard.
inline unsigned Random(Seed* seed){unsigned long long value=0x6ac690c5ull*seed->low+seed->high;seed->low=(unsigned)value;seed->high=(unsigned)(value>>32);return (unsigned)value;}
inline int Limited(Seed* seed,int max){if(max<=0)return 0;if((max-1)&max)return Random(seed)%static_cast<unsigned>(max);return Random(seed)&(max-1);}
// 0x0000000140327150
int sub_0000000140327150(unsigned char version,Seed* seed,Record* record,int level,int type,int force){if(level<=0)level=1;if(record->eligible<=0||record->disabled||record->minLevel>level)return 0;if(!force){int chance=record->rarity-sub_00000001402593D0(version,level);if(chance>0&&Limited(seed,chance)!=0)return 0;}if(type!=-1&&record->type!=type)return 0;return 1;}
