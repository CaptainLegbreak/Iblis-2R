#include <atomic>
#include <new>

using Size=unsigned long long;
extern "C" __declspec(dllimport) void InitializeCriticalSection(void*);
struct IAllocator{virtual void Slot0();virtual void*Allocate(Size,Size);};
struct DefaultAllocator{const void*pVtbl;};
extern const char g_0000000141788AB8[]; // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8; // 0x0000000141F2E6B8
extern IAllocator*g_0000000141F2E780; // 0x0000000141F2E780
inline IAllocator*GetAllocator_7CA1F0(){if(!g_0000000141F2E780){g_0000000141F2E6B8.pVtbl=g_0000000141788AB8;g_0000000141F2E780=reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);}return g_0000000141F2E780;}
struct Ref_7CA1F0;
struct RefVTable_7CA1F0{void(*slot0)();void(*slot1)();void(*Destroy)(Ref_7CA1F0*);void(*Delete)(Ref_7CA1F0*);};
struct Ref_7CA1F0{const RefVTable_7CA1F0*table;std::atomic<long>uses,weaks;Ref_7CA1F0():uses(1),weaks(1){}};
extern const RefVTable_7CA1F0 g_00000001417548F0; // 0x00000001417548F0
// non-original observed control-block/vtable ABI view. Critical-section storage is exactly the platform40-byte object allocated after the16-byte reference prefix.
struct Block_7CA1F0:Ref_7CA1F0{char criticalSection[40];Block_7CA1F0(){table=&g_00000001417548F0;InitializeCriticalSection(criticalSection);}};
static inline bool IncrementIfLive_7CA1F0(Ref_7CA1F0*r){long count;do{count=r->uses.load(std::memory_order_relaxed);if(!count)return false;}while(!r->uses.compare_exchange_strong(count,count+1,std::memory_order_seq_cst));return true;}
static inline void Release_7CA1F0(Ref_7CA1F0*r){if(r && r->uses.fetch_sub(1,std::memory_order_acq_rel)==1){r->table->Destroy(r);if(r->weaks.fetch_sub(1,std::memory_order_acq_rel)==1)r->table->Delete(r);}}
struct Weak_7CA1F0{void*object;Ref_7CA1F0*rep;};
struct Owner_7CA1F0{char prefix[0x398];Weak_7CA1F0 weak;};
// non-original pointer-value boundaries carry only the actual pointer fields; ordinary assignments add no reads or unseen storage.
template<class T>struct Pointer_7CA1F0{T*value;Pointer_7CA1F0(){}Pointer_7CA1F0&operator=(T*p){value=p;return *this;}operator T*()const{return value;}T*operator->()const{return value;}};
struct Shared_7CA1F0{Pointer_7CA1F0<void>object;Pointer_7CA1F0<Ref_7CA1F0>rep;Owner_7CA1F0*owner;Shared_7CA1F0(Owner_7CA1F0*);void Assign(void*o,Ref_7CA1F0*r){Ref_7CA1F0*old=rep;object=o;rep=r;Release_7CA1F0(old);}};
static inline long DecrementWeak_7CA1F0(Ref_7CA1F0*r){return r->weaks.fetch_sub(1,std::memory_order_acq_rel)-1;}
static inline void PublishWeak_7CA1F0(Weak_7CA1F0*p,const Shared_7CA1F0*strong){Ref_7CA1F0*r=strong->rep;void*o=strong->object;if(r)r->weaks.fetch_add(1,std::memory_order_relaxed);p->object=o;auto old=p->rep;p->rep=r;if(old && !DecrementWeak_7CA1F0(old))old->table->Delete(old);}
// 0x00000001407CA1F0
Shared_7CA1F0::Shared_7CA1F0(Owner_7CA1F0*p){object=nullptr;rep=nullptr;owner=p;auto r=p->weak.rep;void*o=nullptr;if(r){if(IncrementIfLive_7CA1F0(r))o=p->weak.object;else r=nullptr;}Assign(o,r);if(!object){Block_7CA1F0*block=nullptr;void*memory=GetAllocator_7CA1F0()->Allocate(sizeof(Block_7CA1F0),16);if(memory)block=::new(memory)Block_7CA1F0;
// non-original flat-address alias view preserves the observed block+16 result even when the no-throw allocator returns null; no unseen bytes are initialized.
 Assign(reinterpret_cast<void*>(reinterpret_cast<Size>(block)+16),block);PublishWeak_7CA1F0(&owner->weak,this);}}








// non-original weak-reference publication boundary models the actual two-word weak member at owner+0x398; this natural subobject boundary fixes the final register residue without additional operations.
