
## 2r-lanes0406-esk (esk), 2026-12-16 23:25:29

Stream get/put buffer construction189 B. Straight initialization183 B; actual C++member ctor same183. Explicit positive flag8 else assignments and independent flag16 end-first calculation restore189 B and all core instructions, leaving26 B final epilogue/store ordering. A labelled non-original compiler-only ReadWriteBarrier after finalstore reduces to13 differing bytes: native MOVRAX,RBX beforelast putEnd store, thenrestoreRBX/RBP/RSI; ours laststore, restoreRBP, MOVRAX,RBX, restoreRBX/RSI. Late deferred-end destructor (actual observed store, not empty destructor) plusbarrier inert13, removed. No extraunused formal/field/padding/instruction inserted. UnusedRSI home save/restore appears naturally in our source too and is NOT the blocker. Core sixzero cursor fields, canonical engine string5CDA0 at38, flags8/16 and masked-capacity end pointers all exact. Need true final initialization/return source mechanism; ordinaryepilogue scheduling isremaining difference. Original-image guardedSHA25688ea02724b7681cdeb79706de7f5af45e33e7306b2a8251c83086fbaba821e4c; excluded recoveredpages untouched, flags unchanged.

```cpp
#include <intrin.h>
struct String_140035890 {char* pData;unsigned long long nSize,nCapacity;char aBuffer[16];};
void sub_000000014005CDA0(String_140035890*,const char*,unsigned long long); // 0x000000014005CDA0
extern const char g_0000000141732118[]; // 0x0000000141732118
struct View_140D3D990 {const char* text;unsigned long long size;};
// Non-original explicit stream buffer/vtable layout inferred from its get/put areas.
struct Stream_140D3D990 {const void* table;char* getBegin;char* getCurrent;char* getEnd;char* putBegin;char* putCurrent;char* putEnd;String_140035890 text;unsigned flags;Stream_140D3D990(const View_140D3D990&,unsigned);};
// Initializes input/output cursor areas over an owned engine string.
// 0x0000000140D3D990
Stream_140D3D990::Stream_140D3D990(const View_140D3D990& source,unsigned flags){auto p=this;auto q=&source;p->getBegin=nullptr;p->getCurrent=nullptr;p->getEnd=nullptr;p->putBegin=nullptr;p->putCurrent=nullptr;p->putEnd=nullptr;p->table=g_0000000141732118;sub_000000014005CDA0(&p->text,q->text,q->size);p->flags=flags;char* begin;char* end;if(flags&8){begin=p->text.pData;end=begin+p->text.nSize;}else{begin=nullptr;end=nullptr;}p->getBegin=begin;p->getEnd=end;p->getCurrent=begin;char* putEnd=nullptr;char* putBegin;if(flags&16){putEnd=p->text.pData+(p->text.nCapacity&0x7fffffffffffffffull);putBegin=p->text.pData;}else putBegin=nullptr;p->putBegin=putBegin;p->putCurrent=putBegin;p->putEnd=putEnd;/* non-original compiler barrier preserves observed construction-store ordering */ _ReadWriteBarrier();return;}

```
