#include <intrin.h>
#include <string.h>
struct Sink_12CAE00{virtual void Slot0();virtual int Consume(char**,unsigned long long*);};
// Non-original equivalent byte iterator advancement boundary.
struct Cursor_12CAE00{char*pointer;char&operator[](unsigned long long count){return pointer[count];}};
struct Buffer_12CAE00{char pad0[0x150];char*data;unsigned long long size;char pad160[0x60];unsigned long long sink;};
// Non-original inferred tagged inline-or-pointer sink and buffered consumption prefix.
// Non-original modulo-address arithmetic boundaries retain the native byte-erase subtraction order.
inline unsigned long long Sub_12CAE00(unsigned long long a,unsigned long long b){unsigned long long out;_subborrow_u64(0,a,b,&out);return out;}
inline unsigned long long Add_12CAE00(unsigned long long a,unsigned long long b){unsigned long long out;_addcarry_u64(0,a,b,&out);return out;}
// 0x00000001412CAE00
bool sub_00000001412CAE00(Buffer_12CAE00*p){auto old=p->size;if(!old)return true;auto size=old;auto data=p->data;auto sink=(Sink_12CAE00*)&p->sink;if(*(unsigned char*)sink&1)sink=(Sink_12CAE00*)(*(unsigned long long*)sink&~1ull);int consumed=sink->Consume(&data,&size);if(consumed>0){auto begin=p->data;Cursor_12CAE00 cursor{begin};auto end=&cursor[(long long)consumed];if(begin!=end){auto length=Add_12CAE00(Sub_12CAE00(p->size,(unsigned long long)end),(unsigned long long)begin);memcpy(begin,end,length);p->size=Add_12CAE00(Sub_12CAE00((unsigned long long)begin,(unsigned long long)p->data),length);}return (long long)consumed==old;}return false;}
