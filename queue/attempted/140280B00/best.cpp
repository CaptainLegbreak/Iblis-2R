#include "D2Assert.h"
// Non-original minimal unit animation prefixes and signed24-bit sequence index carrier.
struct Frame{char pad[5];unsigned char flags;};struct Sequence{Frame* frames;Frame* At(const int& index)const{return frames+index;}};struct Unit{int type;char p[8];int mode;char pad[0x60];unsigned char* flags;};
Sequence* sub_00000001402D4C60(Unit*); // 0x00000001402D4C60
// 0x0000000140280B00
int sub_0000000140280B00(Unit* unit,int index){D2_ASSERT(unit);if(index>=144)return 0;switch(unit->type){case 0:if(unit->mode==18)break;/* fall through */case 1:if(unit->mode==14)break;/* fall through */default:return unit->flags[0x10+index];}auto sequence=sub_00000001402D4C60(unit);if(!sequence||!sequence->frames)return 0;// Non-original explicit24-bit sign extension preserves the observed truncation for every input bit pattern.
int ordinal=(int)((unsigned)index<<8)>>8;auto frame=sequence->At(ordinal);D2_ASSERT(frame);return frame->flags;}
