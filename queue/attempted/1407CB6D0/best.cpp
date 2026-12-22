#include "D2R/Allocator.h"
#include <atomic>
#include <new>

using Size=unsigned long long;
extern "C" __declspec(dllimport) void InitializeCriticalSection(void*);
struct D2CriticalSectionStrc;
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(D2CriticalSectionStrc* pSection);
extern "C" int memcmp(const void* pA, const void* pB, unsigned long long nSize);
extern "C" unsigned long long strlen(const char* sz);
#pragma intrinsic(strlen)


struct Ref_7CA1F0;
struct RefVTable_7CA1F0{void(*slot0)();void(*slot1)();void(*Destroy)(Ref_7CA1F0*);void(*Delete)(Ref_7CA1F0*);};
struct Ref_7CA1F0{const RefVTable_7CA1F0*table;std::atomic<long>uses,weaks;Ref_7CA1F0():uses(1),weaks(1){}};
extern const RefVTable_7CA1F0 g_00000001417548F0; // 0x00000001417548F0
// non-original observed control-block/vtable ABI view. Critical-section storage is exactly the platform40-byte object allocated after the16-byte reference prefix.
struct Block_7CA1F0:Ref_7CA1F0{char criticalSection[40];Block_7CA1F0(){table=&g_00000001417548F0;InitializeCriticalSection(criticalSection);}};
static inline bool IncrementIfLive_7CA1F0(Ref_7CA1F0*r){long count;do{count=r->uses.load(std::memory_order_relaxed);if(!count)return false;}while(!r->uses.compare_exchange_strong(count,count+1,std::memory_order_seq_cst));return true;}
static inline void Release_7CA1F0(Ref_7CA1F0*r){if(r && r->uses.fetch_sub(1,std::memory_order_acq_rel)==1){r->table->Destroy(r);if(r->weaks.fetch_sub(1,std::memory_order_acq_rel)==1)r->table->Delete(r);}}
struct StringView_1407CB6D0
{
    const char* pText;                      // 0x00
    unsigned long long nLength;             // 0x08
    __forceinline StringView_1407CB6D0(const char* sz) : pText(sz), nLength(*sz ? strlen(sz) : 0) {}
};
struct Name_1407CB6D0
{
    const char* pText;                      // 0x00
    unsigned long long nLength;             // 0x08
    __forceinline int Compare(const StringView_1407CB6D0& tOther) const
    {
        const unsigned long long nShared = tOther.nLength < nLength ? tOther.nLength : nLength;
        const int nOrder = nShared ? memcmp(pText, tOther.pText, nShared) : 0;
        return nOrder ? nOrder : static_cast<int>(nLength - tOther.nLength);
    }
};
struct Weak_7CA1F0{void*object;Ref_7CA1F0*rep;};
struct Owner_7CA1F0{Name_1407CB6D0 tName;char prefix[0x398-0x10];Weak_7CA1F0 weak;};
// non-original pointer-value boundaries carry only the actual pointer fields; ordinary assignments add no reads or unseen storage.
template<class T>struct Pointer_7CA1F0{T*value;Pointer_7CA1F0(){}Pointer_7CA1F0&operator=(T*p){value=p;return *this;}operator T*()const{return value;}T*operator->()const{return value;}};
struct Shared_7CA1F0{Pointer_7CA1F0<void>object;Pointer_7CA1F0<Ref_7CA1F0>rep;Owner_7CA1F0*owner;__declspec(noinline) Shared_7CA1F0(Owner_7CA1F0*);Shared_7CA1F0(Shared_7CA1F0&&t){object=t.object;rep=t.rep;owner=t.owner;t.object=nullptr;t.rep=nullptr;}void Assign(void*o,Ref_7CA1F0*r){Ref_7CA1F0*old=rep;object=o;rep=r;Release_7CA1F0(old);}~Shared_7CA1F0(){Release_7CA1F0(rep);}};
static inline long DecrementWeak_7CA1F0(Ref_7CA1F0*r){return r->weaks.fetch_sub(1,std::memory_order_acq_rel)-1;}
static inline void PublishWeak_7CA1F0(Weak_7CA1F0*p,const Shared_7CA1F0*strong){Ref_7CA1F0*r=strong->rep;void*o=strong->object;if(r)r->weaks.fetch_add(1,std::memory_order_relaxed);p->object=o;auto old=p->rep;p->rep=r;if(old && !DecrementWeak_7CA1F0(old))old->table->Delete(old);}
// The callee, matched at its own address; here so the compiler sees that it keeps no pointer to the new object.
// 0x00000001407CA1F0
Shared_7CA1F0::Shared_7CA1F0(Owner_7CA1F0*p){object=nullptr;rep=nullptr;owner=p;auto r=p->weak.rep;void*o=nullptr;if(r){if(IncrementIfLive_7CA1F0(r))o=p->weak.object;else r=nullptr;}Assign(o,r);if(!object){Block_7CA1F0*block=nullptr;void*memory=GetAllocator()->Allocate(sizeof(Block_7CA1F0),16);if(memory)block=::new(memory)Block_7CA1F0;
// non-original flat-address alias view preserves the observed block+16 result even when the no-throw allocator returns null; no unseen bytes are initialized.
 Assign(reinterpret_cast<void*>(reinterpret_cast<Size>(block)+16),block);PublishWeak_7CA1F0(&owner->weak,this);}}

struct D2LockStrc
{
    D2CriticalSectionStrc* pSection;        // 0x00
};
void sub_0000000140090F10(D2LockStrc* pUnused, D2LockStrc& tLock);   // 0x0000000140090F10
// iblis: differs the first argument is unused and the linker dropped it, so the real value can't be known; this view passes the lock itself, as 0x140090FE0 does
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)
static __forceinline bool AddRefIfUsed(Ref_7CA1F0* pRef)
{
    long nCount = pRef->uses.load(std::memory_order_relaxed);
    while (nCount != 0)
    {
        const long nOld = _InterlockedCompareExchange(reinterpret_cast<long volatile*>(&pRef->uses), nCount + 1, nCount);
        if (nOld == nCount)
            return true;
        nCount = nOld;
    }
    return false;
}
// A file held while it is read: takes a use of the shared state if there is one left, and the lock.
struct Held_1407CB6D0 : D2LockStrc
{
    Ref_7CA1F0* pRefCount;                  // 0x08
    Owner_7CA1F0* pOwner;                   // 0x10
    __forceinline Held_1407CB6D0(const Shared_7CA1F0& tFile)
    {
        pSection = static_cast<D2CriticalSectionStrc*>(static_cast<void*>(tFile.object));
        pRefCount = tFile.rep;
        Take();
        pOwner = tFile.owner;
    }
    __forceinline void Take()
    {
        if (Ref_7CA1F0* const pRef = pRefCount)
        {
            long nCount = pRef->uses.load(std::memory_order_relaxed);
            do
            {
                if (nCount == 0)
                {
                    pSection = nullptr;
                    break;
                }
            } while (!pRef->uses.compare_exchange_strong(nCount, nCount + 1));
        }
    }
    __forceinline ~Held_1407CB6D0()
    {
        Release_7CA1F0(pRefCount);
    }
};
struct OptionalFile_1407CB6D0
{
    __declspec(align(8)) char aFile[sizeof(Shared_7CA1F0)];   // 0x00
    bool bHasValue;                         // 0x18
    __forceinline OptionalFile_1407CB6D0() : bHasValue(false) {}
    __forceinline OptionalFile_1407CB6D0(Shared_7CA1F0&& tFile) : bHasValue(true) { new (aFile) Shared_7CA1F0(static_cast<Shared_7CA1F0&&>(tFile)); }
};
struct Owners_1407CB6D0
{
    Owner_7CA1F0** pData;                   // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    __forceinline Owner_7CA1F0** begin() { return pData; }
    __forceinline Owner_7CA1F0** end() { return pData + nSize; }
};
struct Folder_1407CB6D0
{
    Owners_1407CB6D0 tOwners;               // 0x00
    char pad018[0x120 - 0x18];
};
struct Store_1407CB6D0
{
    char pad000[0xA0];
    Folder_1407CB6D0 aFolders[4];           // 0xA0
    OptionalFile_1407CB6D0 sub_00000001407CB6D0(unsigned int nFolder, const char* szName);
};

// The folder's file of that name, or nothing.
// 0x00000001407CB6D0
OptionalFile_1407CB6D0 Store_1407CB6D0::sub_00000001407CB6D0(unsigned int nFolder, const char* szName)
{
    Owners_1407CB6D0& tOwners = aFolders[nFolder].tOwners;
    for (Owner_7CA1F0* pOwner : tOwners)
    {
        Shared_7CA1F0 tFile(pOwner);
        int nOrder;
        {
            Held_1407CB6D0 tHeld(tFile);
            sub_0000000140090F10(&tHeld, tHeld);
            nOrder = tHeld.pOwner->tName.Compare(szName);
            LeaveCriticalSection(tHeld.pSection);
        }
        if (nOrder == 0)
            return OptionalFile_1407CB6D0(static_cast<Shared_7CA1F0&&>(tFile));
    }
    return OptionalFile_1407CB6D0();
}
