#include "D2Assert.h"
struct Object_14024EE60{char pad[0x40];void*pSlots;int nPackedCount,position;char pad50[0xc];int target;char pad60[0x10];void*pFallback;char pad78[0xb0];unsigned flags;};
int sub_000000014024EE60(Object_14024EE60*,int); // 0x000000014024EE60
struct Holder{Object_14024EE60*object;};
inline bool Alternate(Object_14024EE60*object){if(!object)return false;return ((object->flags>>26)&1)!=0;}
inline int Position(Object_14024EE60*object){D2_ASSERT(object);return object->position>>8;}
inline int Target(Object_14024EE60*object){D2_ASSERT(object);return object->target>>8;}
// 0x000000014023B9E0
int sub_000000014023B9E0(Holder*holder){auto object=holder->object;bool alternate=Alternate(object);int position;if(alternate||object->pSlots)position=Position(object);else position=Target(object);if(alternate)return position&1;return position>=sub_000000014024EE60(object,position);}
