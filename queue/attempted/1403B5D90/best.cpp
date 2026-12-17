#include "D2Assert.h"
struct Seed{unsigned low,high;};struct Unit{char pad[0x28];Seed seed;char pad2[0x18d];unsigned char version;};
struct Record_1401B7560;struct Damage{char pad[0x18];int physical;};
Record_1401B7560* sub_000000014006CD90(unsigned char,int); // 0x14006CD90
// Inferred external calculation signatures from observed five argument slots, without substituted bodies.
int sub_0000000140292F40(unsigned char,Unit*,int,int,int); // 0x140292F40
int sub_0000000140293180(unsigned char,Unit*,int,int,int); // 0x140293180
inline unsigned Random(Seed* seed){unsigned long long value=0x6ac690c5ULL*seed->low+seed->high;seed->low=(unsigned)value;seed->high=(unsigned)(value>>32);return(unsigned)value;}
// non-original: reconstructed limited-roll boundary stages the observed high-word commit after the selected reduction path.
inline int Limited(Seed* seed,int max){if(max<=0)return 0;unsigned long long value=0x6ac690c5ULL*seed->low+seed->high;seed->low=(unsigned)value;if((max-1)&max){unsigned result=(unsigned)value%static_cast<unsigned>(max);seed->high=(unsigned)(value>>32);return result;}seed->high=(unsigned)(value>>32);return (unsigned)value&(max-1);}
// 0x1403B5D90
void sub_00000001403B5D90(Unit* unit,Damage* damage,int skill,int level){unsigned char version=unit?unit->version:0;if(!sub_000000014006CD90(version,skill))return;int low=sub_0000000140292F40(version,unit,skill,level,0);int high=sub_0000000140293180(version,unit,skill,level,0);D2_ASSERT(unit);int roll=Limited(&unit->seed,high-low);damage->physical+=roll+low;}
