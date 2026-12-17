
## 2r-lanes0406-esk (esk), 2026-12-16 23:25:14

One fresh baseline175/187 B. Actual native class is same identical Message construction187 B family as prior727C00, differing onlyowner flag2 and field20. Reused audited cached-empty source; same persistent zeroEDI/ownerRSI/common epilogue instead of native immediate zeros/ownerRDI/split epilogue. Prior six probes on727C00 covered base/payload phases, metadata pointer/hasbits/cache types, volatile initialization and early-return paths; all known families exhausted, so no duplicate compiles here. Canonical713320 and actual allocator/vtable retained. Original-image runnerSHA25688ea02724b7681cdeb79706de7f5af45e33e7306b2a8251c83086fbaba821e4c; recovered pages excluded.

```cpp
inline void* operator new(unsigned long long,void* p){return p;}
struct IAllocator_1404E56B0 {virtual void Slot0();virtual void* Allocate(unsigned long long,unsigned long long);};
struct DefaultAllocator_1404E56B0 {const void* table;};
extern const char g_0000000141788AB8[]; // 0x0000000141788AB8
extern DefaultAllocator_1404E56B0 g_0000000141F2E6B8; // 0x0000000141F2E6B8
extern IAllocator_1404E56B0* g_0000000141F2E780; // 0x0000000141F2E780
inline IAllocator_1404E56B0* GetAllocator_1404E56B0(){if(!g_0000000141F2E780){g_0000000141F2E6B8.table=g_0000000141788AB8;g_0000000141F2E780=(IAllocator_1404E56B0*)&g_0000000141F2E6B8;}return g_0000000141F2E780;}
struct ProtoString_1413B9650;
ProtoString_1413B9650* sub_0000000140713320(); // 0x0000000140713320
extern ProtoString_1413B9650* g_0000000141DEAF58; // 0x0000000141DEAF58
extern const char g_000000014174E620[]; // 0x000000014174E620
// Non-original explicit generated-message layout and vtable view.
struct Message_1404E56B0 {const void* table;unsigned long long zero8,zero10;ProtoString_1413B9650* strings[3];unsigned short flags;Message_1404E56B0(){zero8=0;table=g_000000014174E620;sub_0000000140713320();zero10=0;auto empty=g_0000000141DEAF58;strings[0]=empty;strings[1]=empty;strings[2]=empty;flags=0;}};
struct Owner_1404E56B0 {char unknown[16];unsigned flags;char unknown14[0x20-0x14];Message_1404E56B0* message;};
// Lazily constructs the flagged nested message.
// 0x00000001404E56B0
Message_1404E56B0* sub_00000001404E56B0(Owner_1404E56B0* p){p->flags|=2;if(!p->message){auto allocator=GetAllocator_1404E56B0();auto memory=allocator->Allocate(56,16);p->message=new(memory)Message_1404E56B0;}return p->message;}

```

## 2r-mkh0 (esk), 2026-12-17 01:14:23

Authenticated documented original compatibility runner, recovered pages excluded. Read full peer ATTEMPTS; reproduced honest175/187B baseline. New ordinary memset mechanism (proven by exact139F520/1432530) gives183/185B variants with correct ownerRDI and native split allocation-null epilogues. Metadata scalar plus phase-separated cache/group and two-byte memset retain zero-register/immediate-store scheduling residue. Typed pointer metadata/32bit hasbits-cache/two-bool partition gives exact187B length but30 register bytes (persistent zeroEDI/ownerRSI); tool-best retained honestly. Strong hybrid185 source saved locally alongside baseline and partition source; no exact claim. Putting vtable source initialization before metadata restores native LEA/store ordering under new phase. No repeated old atomic/volatile/early-return families; no invented padding/ABI/flags. Field partitions remain explicitly inferred; do not assert CachedSize/atomic identity. Credit peer full reconstruction, new campaign bounded by body evidence.
