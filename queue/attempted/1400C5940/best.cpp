#include <intrin.h>
#include <string.h>
using U64=unsigned long long;
struct State_BC9CC0{unsigned value:24,phase:2,reserved:2,remaining:2,high:2;};
// Non-original local bitfield value view refines the two high bits; canonical encoder State remains unchanged.
struct StateView_DD150{unsigned value:24,phase:2,reserved:2,remaining:2,pending:1,consume:1;};
static_assert(sizeof(StateView_DD150)==sizeof(State_BC9CC0),"observed32-bit state");
int sub_0000000140B4F920(unsigned,char*,State_BC9CC0*); // 0x0000000140B4F920
struct Input_DD150{const unsigned*current,*end;};struct Count_DD150{U64*count;};
static inline unsigned Word_DD150(const State_BC9CC0*p){unsigned bits;memcpy(&bits,p,4);return bits;}// non-original actual32-bit state publication boundary keeps the complete value in registers before its single store.
static inline void Store_DD150(State_BC9CC0*p,unsigned bits){_ReadWriteBarrier();memcpy(p,&bits,4);}
// non-original raw-state observation via memcpy avoids aliasing bitfield structure as an unrelated scalar; all observed bits and status paths preserved.
// 0x00000001400C5940
int sub_00000001400C5940(Input_DD150*input,Count_DD150*out,State_BC9CC0*state,unsigned flags){unsigned scratch;Input_DD150 temp;unsigned bits=Word_DD150(state);int status=(bits&0x0c000000)?1:((bits&0x03000000)?2:0);if(bits&0x40000000){bool consume=(bits>>31)!=0;Store_DD150(state,bits&0x3fffffff);scratch=0xfffd;temp.current=&scratch;temp.end=&scratch+1;int result=sub_00000001400C5940(&temp,out,state,flags);if(result){if(result!=3)Store_DD150(state,(Word_DD150(state)&0x3fffffff)|(unsigned(consume)<<31)|0x40000000);return result;}if(consume)++input->current;status=0;}while(input->current!=input->end){bits=Word_DD150(state);StateView_DD150 next;memcpy(&next,state,4);next.consume=next.reserved==0;memcpy(state,&next,4);status=sub_0000000140B4F920(*input->current,reinterpret_cast<char*>(&scratch),state);if(status==3){if(!(flags&1))return 3;bits=Word_DD150(state);bool consume=(bits>>31)!=0;Store_DD150(state,bits&0x3fffffff);scratch=0xfffd;temp.current=&scratch;temp.end=&scratch+1;int result=sub_00000001400C5940(&temp,out,state,flags);if(result){if(result!=3)Store_DD150(state,(Word_DD150(state)&0x3fffffff)|(unsigned(consume)<<31)|0x40000000);return result;}if(consume)++input->current;status=0;}else{if(status!=1){++*out->count;if(status==2)continue;}++input->current;}}return status;}
