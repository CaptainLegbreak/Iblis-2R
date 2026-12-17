#include <intrin.h>
struct String_140035890 {char* pData;unsigned long long nSize,nCapacity;char aBuffer[16];};
void sub_000000014005CDA0(String_140035890*,const char*,unsigned long long); // 0x000000014005CDA0
extern const char g_0000000141732118[]; // 0x0000000141732118
struct View_140D3D990 {const char* text;unsigned long long size;};
// Non-original explicit stream buffer/vtable layout inferred from its get/put areas.
struct Stream_140D3D990 {const void* table;char* getBegin;char* getCurrent;char* getEnd;char* putBegin;char* putCurrent;char* putEnd;String_140035890 text;unsigned flags;};
// Non-original deferred final cursor publication preserves its observed ordering after capturing the returned object.
struct FinalEnd_140D3D990 {Stream_140D3D990* object;char* end;~FinalEnd_140D3D990(){object->putEnd=end;_ReadWriteBarrier();}};
// Initializes input/output cursor areas over an owned engine string.
// 0x0000000140D3D990
Stream_140D3D990* sub_0000000140D3D990(Stream_140D3D990* p,const View_140D3D990* q,unsigned flags){p->getBegin=nullptr;p->getCurrent=nullptr;p->getEnd=nullptr;p->putBegin=nullptr;p->putCurrent=nullptr;p->putEnd=nullptr;p->table=g_0000000141732118;sub_000000014005CDA0(&p->text,q->text,q->size);p->flags=flags;char* begin;char* end;if(flags&8){begin=p->text.pData;end=begin+p->text.nSize;}else{begin=nullptr;end=nullptr;}p->getBegin=begin;p->getEnd=end;p->getCurrent=begin;char* putEnd=nullptr;char* putBegin;if(flags&16){putEnd=p->text.pData+(p->text.nCapacity&0x7fffffffffffffffull);putBegin=p->text.pData;}else putBegin=nullptr;p->putBegin=putBegin;p->putCurrent=putBegin;FinalEnd_140D3D990 finish{p,putEnd};return p;}
