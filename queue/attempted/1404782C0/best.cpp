#include <string.h>
using U64=unsigned long long;
extern "C" U64 strlen(const char*);
#pragma intrinsic(strlen)
struct sub_000000014005EDA0_Target{void*pArg1;void*pArg2;};
void*sub_000000014005EDA0(sub_000000014005EDA0_Target*,const char*,void*); // 0x14005EDA0
U64 sub_000000014005F000(const char*,U64,const char*,U64,U64); // 0x14005F000
// iblis: differs Real verified05F220 returns an integer offset and uses size/start scalars; old05EEF0 wrapper declarations erased them as pointers.
struct String{char*data;U64 size;};
inline void Erase(String*s,U64 pos,U64 count){auto remaining=s->size-pos;if(count>=remaining)count=remaining;if(count){auto next=s->size-count;auto tail=next-pos;if(tail)memmove(s->data+pos,s->data+pos+count,tail);s->data[next]=0;s->size=next;}}
// non-original integer interpretation of canonical05EEF0 legacy pointer result reflects observed offset arithmetic; memmove preserves defined overlapping erase semantics.
// 0x1404782C0
void sub_00000001404782C0(String*s){char token[]="\xee\x81\xbe";static U64 removal=strlen(token)+1;U64 pos=sub_000000014005F000(s->data,s->size,token,0,strlen(token));while(pos!=~0ull){Erase(s,pos,removal);pos=reinterpret_cast<U64>(sub_000000014005EDA0(reinterpret_cast<sub_000000014005EDA0_Target*>(s),token,nullptr));}}
