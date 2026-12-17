#include <intrin.h>
#include <string.h>
using U64=unsigned long long;
struct State_BC9CC0{unsigned value:24,phase:2,reserved:2,remaining:2,high:2;};
// Non-original local bitfield value view refines the two high bits; canonical encoder State remains unchanged.
struct StateView_DCD90{unsigned value:24,phase:2,reserved:2,remaining:2,pending:1,consume:1;};
static_assert(sizeof(StateView_DCD90)==sizeof(State_BC9CC0),"observed32-bit state");
int sub_0000000140BC9CC0(unsigned,char*,State_BC9CC0*); // 0x0000000140BC9CC0
struct Input_DCD90{const char32_t*current,*end;bool Empty()const{return current==end;}void Advance(){++current;}};struct Output_DCD90{char*current,*end;bool Full()const{return current==end;}void Put(char value){*current++=value;}};
static inline unsigned Word_DCD90(const State_BC9CC0*p){unsigned bits;memcpy(&bits,p,4);return bits;}// non-original actual32-bit state publication boundary keeps the complete value in registers before its single store.
static inline void Store_DCD90(State_BC9CC0*p,unsigned bits){_ReadWriteBarrier();memcpy(p,&bits,4);}
// non-original raw-state observation via memcpy avoids aliasing bitfield structure as an unrelated scalar; all observed bits and status paths preserved.
// 0x00000001400DCD90
int sub_00000001400DCD90(Input_DCD90*input,Output_DCD90*out,State_BC9CC0*state,unsigned flags){char32_t scratch;Input_DCD90 temp;unsigned bits=Word_DCD90(state);int status=(bits&0x0c000000)?1:((bits&0x03000000)?2:0);if(bits&0x40000000){bool consume=(bits>>31)!=0;Store_DCD90(state,bits&0x3fffffff);scratch=0xfffd;temp.current=&scratch;temp.end=&scratch+1;int result=sub_00000001400DCD90(&temp,out,state,flags);if(result){if(result!=3)Store_DCD90(state,(Word_DCD90(state)&0x3fffffff)|(unsigned(consume)<<31)|0x40000000);return result;}if(consume)input->Advance();status=0;}while(!input->Empty()){bits=Word_DCD90(state);State_BC9CC0 next=*state;next.high=(next.high&1)|((next.reserved==0)?2:0);*state=next;unsigned saved=Word_DCD90(state);status=sub_0000000140BC9CC0(*input->current,reinterpret_cast<char*>(&scratch),state);if(status==3){if(!(flags&1))return 3;bits=Word_DCD90(state);bool consume=(bits>>31)!=0;Store_DCD90(state,bits&0x3fffffff);char32_t replacement=0xfffd;temp.current=&replacement;temp.end=&replacement+1;int result=sub_00000001400DCD90(&temp,out,state,flags);if(result){if(result!=3)Store_DCD90(state,(Word_DCD90(state)&0x3fffffff)|(unsigned(consume)<<31)|0x40000000);return result;}if(consume)input->Advance();status=0;}else{if(status!=1){if(out->Full()){Store_DCD90(state,saved);return 2;}out->Put((char)scratch);if(status==2)continue;}input->Advance();}}return status;}
