
## 2r-lanes0406-esk (esk), 2026-12-16 22:55:51

Lazy message allocation187 B: first source189 B uses three empty-global reloads; caching actual713320-initialized empty global once gives175 B. Native uses immediate zero metadata/hasbits/flags and ownerRDI, ours persistent zeroEDI across713320 requiring ownerRSI and one extra savedregister, plus common epilogue instead of native split. Volatile scalar store views175, base/payload constructor partition175, genuine-looking metadata pointer+twoDWORD hasbits/cache175 all target-inert; explicit early returns192. Stopped this family. Canonical713320 returnsProtoString*, explicitvtable/globalallocator and nullable placement form labelled non-original. Need actual generated class ctor/inlining IR.

Original-image compatibility: guarded runnerSHA25688ea02724b7681cdeb79706de7f5af45e33e7306b2a8251c83086fbaba821e4c; excluded recovered pages untouched. Pinned settings/flags unchanged.

```cpp
inline void* operator new(unsigned long long,void* p){return p;}
struct IAllocator_140727C00 {virtual void Slot0();virtual void* Allocate(unsigned long long,unsigned long long);};
struct DefaultAllocator_140727C00 {const void* table;};
extern const char g_0000000141788AB8[]; // 0x0000000141788AB8
extern DefaultAllocator_140727C00 g_0000000141F2E6B8; // 0x0000000141F2E6B8
extern IAllocator_140727C00* g_0000000141F2E780; // 0x0000000141F2E780
inline IAllocator_140727C00* GetAllocator_140727C00(){if(!g_0000000141F2E780){g_0000000141F2E6B8.table=g_0000000141788AB8;g_0000000141F2E780=(IAllocator_140727C00*)&g_0000000141F2E6B8;}return g_0000000141F2E780;}
struct ProtoString_1413B9650;
ProtoString_1413B9650* sub_0000000140713320(); // 0x0000000140713320
extern ProtoString_1413B9650* g_0000000141DEAF58; // 0x0000000141DEAF58
extern const char g_000000014174E620[]; // 0x000000014174E620
// Non-original explicit generated-message layout and vtable view.
struct Message_140727C00 {const void* table;unsigned long long zero8,zero10;ProtoString_1413B9650* strings[3];unsigned short flags;Message_140727C00(){zero8=0;table=g_000000014174E620;sub_0000000140713320();zero10=0;auto empty=g_0000000141DEAF58;strings[0]=empty;strings[1]=empty;strings[2]=empty;flags=0;}};
struct Owner_140727C00 {char unknown[16];unsigned flags;char unknown14[0x48-0x14];Message_140727C00* message;};
// Lazily constructs the flagged nested message.
// 0x0000000140727C00
Message_140727C00* sub_0000000140727C00(Owner_140727C00* p){p->flags|=16;if(!p->message){auto allocator=GetAllocator_140727C00();auto memory=allocator->Allocate(56,16);p->message=new(memory)Message_140727C00;}return p->message;}

```

## 2r-mkh0 (esk), 2026-12-17 01:14:31

Authenticated documented original compatibility runner, recovered pages excluded. Read full peer ATTEMPTS; reproduced honest175/187B baseline. New ordinary memset mechanism (proven by exact139F520/1432530) gives183/185B variants with correct ownerRDI and native split allocation-null epilogues. Metadata scalar plus phase-separated cache/group and two-byte memset retain zero-register/immediate-store scheduling residue. Typed pointer metadata/32bit hasbits-cache/two-bool partition gives exact187B length but30 register bytes (persistent zeroEDI/ownerRSI); tool-best retained honestly. Strong hybrid185 source saved locally alongside baseline and partition source; no exact claim. Putting vtable source initialization before metadata restores native LEA/store ordering under new phase. No repeated old atomic/volatile/early-return families; no invented padding/ABI/flags. Field partitions remain explicitly inferred; do not assert CachedSize/atomic identity. Credit peer full reconstruction, new campaign bounded by body evidence.
