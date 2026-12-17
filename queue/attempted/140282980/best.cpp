#include "D2Assert.h"
struct Object_140295E20{char pad[0x40];void*pSlots;int nPackedCount,position;char pad50[0xc];int target;char pad60[0x10];void*pFallback;char pad78[0xb0];unsigned flags;};
int sub_0000000140295E20(Object_140295E20*,int); // 0x0000000140295E20
struct Holder{Object_140295E20*object;};
inline bool Alternate(Object_140295E20*object){if(!object)return false;return ((object->flags>>26)&1)!=0;}
inline int Position(Object_140295E20*object){D2_ASSERT(object);return object->position>>8;}
inline int Target(Object_140295E20*object){D2_ASSERT(object);return object->target>>8;}
// 0x0000000140282980
int sub_0000000140282980(Holder*holder){auto object=holder->object;bool alternate=Alternate(object);int position;if(alternate||object->pSlots)position=Position(object);else position=Target(object);if(alternate)return position&1;return position>=sub_0000000140295E20(object,position);}
