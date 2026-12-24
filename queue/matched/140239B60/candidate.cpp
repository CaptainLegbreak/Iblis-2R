#include "D2Assert.h"
// Non-original minimal unit animation prefixes and signed24-bit sequence index carrier.
struct Frame{char pad[5];unsigned char flags;};struct Sequence{Frame* frames;Frame* At(const int& index)const{return frames+index;}};struct Unit{int type;char p[8];int mode;char pad[0x60];unsigned char* flags;};
struct Object_1402387A0;
struct Info_1402387A0;
Info_1402387A0* sub_000000014028B420(Object_1402387A0*); // 0x000000014028B420
// 0x0000000140239B60
int sub_0000000140239B60(Unit* unit,int index){D2_ASSERT(unit);if(index>=144)return 0;switch(unit->type){case 0:if(unit->mode==18)break;/* fall through */case 1:if(unit->mode==14)break;/* fall through */default:return unit->flags[0x10+index];}auto sequence=reinterpret_cast<Sequence*>(sub_000000014028B420(reinterpret_cast<Object_1402387A0*>(unit)));if(!sequence||!sequence->frames)return 0;// Non-original explicit24-bit sign extension preserves the observed truncation for every input bit pattern.
long long ordinal=(int)((unsigned)index<<8)>>8;D2_ASSERT(sequence->At(ordinal));return sequence->At(ordinal)->flags;}
