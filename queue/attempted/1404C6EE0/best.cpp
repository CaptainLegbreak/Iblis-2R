// iblis: std:c++17
#include "D2R/Allocator.h"
#include <atomic>
#include <new>

using Size=unsigned long long;
extern "C" __declspec(dllimport) void InitializeCriticalSection(void*);
struct D2CriticalSectionStrc;
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(D2CriticalSectionStrc* pSection);
extern "C" void* memmove(void* pDest, const void* pSource, unsigned long long nSize);

struct Ref_7CA1F0;
struct RefVTable_7CA1F0{void(*slot0)();void(*slot1)();void(*Destroy)(Ref_7CA1F0*);void(*Delete)(Ref_7CA1F0*);};
struct Ref_7CA1F0{const RefVTable_7CA1F0*table;std::atomic<long>uses,weaks;Ref_7CA1F0():uses(1),weaks(1){}};
extern const RefVTable_7CA1F0 g_00000001417548F0; // 0x00000001417548F0
// non-original observed control-block/vtable ABI view. Critical-section storage is exactly the platform40-byte object allocated after the16-byte reference prefix.
struct Block_7CA1F0:Ref_7CA1F0{char criticalSection[40];Block_7CA1F0(){table=&g_00000001417548F0;InitializeCriticalSection(criticalSection);}};
static inline bool IncrementIfLive_7CA1F0(Ref_7CA1F0*r){long count;do{count=r->uses.load(std::memory_order_relaxed);if(!count)return false;}while(!r->uses.compare_exchange_strong(count,count+1,std::memory_order_seq_cst));return true;}
static inline void Release_7CA1F0(Ref_7CA1F0*r){if(r && r->uses.fetch_sub(1,std::memory_order_acq_rel)==1){r->table->Destroy(r);if(r->weaks.fetch_sub(1,std::memory_order_acq_rel)==1)r->table->Delete(r);}}
struct Weak_7CA1F0{void*object;Ref_7CA1F0*rep;};
struct Entry_1404C6CB0;
struct Owner_7CA1F0{char prefix[0x360];Entry_1404C6CB0** pFiles;unsigned long long nFiles;char unknown370[0x398-0x370];Weak_7CA1F0 weak;};
// non-original pointer-value boundaries carry only the actual pointer fields; ordinary assignments add no reads or unseen storage.
template<class T>struct Pointer_7CA1F0{T*value;Pointer_7CA1F0(){}Pointer_7CA1F0&operator=(T*p){value=p;return *this;}operator T*()const{return value;}T*operator->()const{return value;}};
struct Shared_7CA1F0{Pointer_7CA1F0<void>object;Pointer_7CA1F0<Ref_7CA1F0>rep;Owner_7CA1F0*owner;__declspec(noinline) Shared_7CA1F0(Owner_7CA1F0*);void Assign(void*o,Ref_7CA1F0*r){Ref_7CA1F0*old=rep;object=o;rep=r;Release_7CA1F0(old);}~Shared_7CA1F0(){Release_7CA1F0(rep);}};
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
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct Owners_1404C6EE0
{
    Owner_7CA1F0** pData;                   // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    __forceinline Owner_7CA1F0** begin() { return pData; }
    __forceinline Owner_7CA1F0** end() { return pData + nSize; }
};
struct Folder_1404C6EE0
{
    void* p00;                              // 0x00
    Owners_1404C6EE0 tOwners;                      // 0x08
    char pad020[0x120 - 0x20];
};
struct Folders_1404C6EE0
{
    Folder_1404C6EE0 a[4];
    __forceinline Folder_1404C6EE0& operator[](unsigned long long n) { return a[n]; }
};
struct Store_1404C6EE0
{
    char pad000[0x98];
    Folders_1404C6EE0 tFolders;                    // 0x98
};
void* sub_00000001407CA910();   // 0x00000001407CA910
void sub_00000001404C6CB0(Owner_7CA1F0* pFolder, Entry_1404C6CB0* pFile);   // 0x00000001404C6CB0
struct Entry_1404CA380;
struct Array_1404CA380
{
    Entry_1404CA380* pData;                 // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10
};
void sub_00000001404CA380(Array_1404CA380* pArray);   // 0x00000001404CA380
struct Names_1404C6EE0 : Array_1404CA380
{
    __forceinline Names_1404C6EE0() { pData = nullptr; nCount = 0; nCapacity = 0; }
    __forceinline ~Names_1404C6EE0() { sub_00000001404CA380(this); }
};
bool sub_00000001407B7930(int nFolder, Array_1404CA380* pNames);   // 0x00000001407B7930
// A character in the list.
struct Character_1404C6EE0
{
    char aUnk00[0x10];                      // 0x00
    char szName[1];                         // 0x10
};
struct Entry_1404CA8D0
{
    Character_1404C6EE0* p;                        // 0x00
};
struct Gap_1404CA8D0
{
    Entry_1404CA8D0* pFirst;                // 0x00
    Entry_1404CA8D0* pAssign;               // 0x08
    Entry_1404CA8D0* pLast;                 // 0x10
};
struct Vector_1404CA8D0
{
    Entry_1404CA8D0* pData;                 // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    Gap_1404CA8D0 InsertGap(Entry_1404CA8D0* pPosition);   // 0x00000001404CA8D0
    __forceinline Entry_1404CA8D0* begin() { return pData; }
    __forceinline Entry_1404CA8D0* end() { return pData + nSize; }
    __forceinline void erase(Entry_1404CA8D0* pWhere)
    {
        Entry_1404CA8D0* const pNext = pWhere + 1;
        memmove(pWhere, pNext, (end() - pNext) * sizeof(*pWhere));
        --nSize;
    }
    __forceinline void insert(Entry_1404CA8D0* pWhere, const Entry_1404CA8D0& tValue)
    {
        Gap_1404CA8D0 tGap = InsertGap(pWhere);
        if (tGap.pFirst == tGap.pAssign)
            new (tGap.pAssign) Entry_1404CA8D0(tValue);
        else
            tGap.pFirst->p = tValue.p;
    }
};
extern Vector_1404CA8D0 g_0000000141E15818;   // 0x0000000141E15818
// iblis: differs the same object seen through this vector element
struct Less_1404C6EE0;
void sub_00000001404CAE10(Entry_1404CA8D0* pFirst, Entry_1404CA8D0* pLast, Entry_1404CA8D0* pBuffer, Less_1404C6EE0* pLess);   // 0x00000001404CAE10
struct Selection_1404C9C90
{
    unsigned long long nIndex;              // 0x00
    bool bHasValue;                         // 0x08
};
extern Selection_1404C9C90 g_0000000141E157F0;   // 0x0000000141E157F0
extern int g_0000000141EF7D84;   // 0x0000000141EF7D84
extern int g_PlayerIndex;   // 0x0000000141EBE5EC
extern bool g_0000000141E15948;   // 0x0000000141E15948
extern const unsigned char* g_0000000141E15830;   // 0x0000000141E15830
extern bool g_0000000141D70682;   // 0x0000000141D70682

// Reads the characters of every file in the folder.
static __forceinline void ReadFolder(Owner_7CA1F0* pOwner)
{
    Shared_7CA1F0 tFile(pOwner);
    sub_0000000140090F10(&reinterpret_cast<D2LockStrc&>(tFile), reinterpret_cast<D2LockStrc&>(tFile));
    Owner_7CA1F0* const pFolder = tFile.owner;
    for (Entry_1404C6CB0 **p = pFolder->pFiles, **pEnd = p + pFolder->nFiles; p != pEnd; ++p)
        sub_00000001404C6CB0(pFolder, *p);
    LeaveCriticalSection(reinterpret_cast<D2LockStrc&>(tFile).pSection);
}
// Keeps the selection inside the list.
static __forceinline void ClampSelection(unsigned long long nCount)
{
    Selection_1404C9C90& tSelection = g_0000000141E157F0;
    if (nCount == 0)
        tSelection.bHasValue = false;
    else if (!tSelection.bHasValue)
    {
        tSelection.nIndex = 0;
        tSelection.bHasValue = true;
    }
    else if (tSelection.nIndex >= nCount)
        tSelection.nIndex = nCount - 1;
}
static __forceinline void StableSort(Entry_1404CA8D0* pFirst, Entry_1404CA8D0* pLast)
{
    const long long nCount = pLast - pFirst;
    if (nCount > 1)
    {
        Entry_1404CA8D0* const pBuffer = static_cast<Entry_1404CA8D0*>(sub_0000000140BB4BD0()->Allocate(nCount * sizeof(Entry_1404CA8D0), 16));
        for (Entry_1404CA8D0 *p = pBuffer, *pEnd = pBuffer + nCount; p != pEnd; ++p)
            new (p) Entry_1404CA8D0();
        sub_00000001404CAE10(pFirst, pLast, pBuffer, nullptr);
        sub_0000000140BB4BD0()->Free(pBuffer);
    }
}
static __forceinline int Compare(const unsigned char* pA, const unsigned char* pB)
{
    int a = *pA++;
    int b = *pB++;
    while (a && a == b)
    {
        a = *pA++;
        b = *pB++;
    }
    return a - b;
}

// Fills the character list from the save files, sorted, with the selection kept inside it and the character of the
// wanted name at the front.
// 0x00000001404C6EE0
void sub_00000001404C6EE0()
{
    Vector_1404CA8D0& tList = g_0000000141E15818;
    tList.nSize = 0;
    if (g_0000000141EF7D84 != 1)
        return;
    Names_1404C6EE0 tNames;
    if (sub_00000001407B7930(g_PlayerIndex, &tNames))
    {
        for (Owner_7CA1F0* pOwner : static_cast<Store_1404C6EE0*>(sub_00000001407CA910())->tFolders[static_cast<unsigned int>(g_PlayerIndex)].tOwners)
            ReadFolder(pOwner);
        ClampSelection(tList.nSize);
        StableSort(g_0000000141E15818.begin(), g_0000000141E15818.end());
        if (g_0000000141E15948)
        {
            for (unsigned long long i = 0; i < tList.nSize; ++i)
            {
                Entry_1404CA8D0* const pEntry = tList.begin() + i;
                Character_1404C6EE0* const pCharacter = pEntry->p;
                if (Compare(reinterpret_cast<const unsigned char*>(pCharacter->szName), g_0000000141E15830) == 0)
                {
                    tList.erase(pEntry);
                    const Entry_1404CA8D0 tEntry = { pCharacter };
                    tList.insert(tList.begin(), tEntry);
                    break;
                }
            }
        }
        g_0000000141D70682 = true;
    }
}
