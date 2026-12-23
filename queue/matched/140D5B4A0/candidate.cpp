// iblis: std:c++17
#include <atomic>
#include <new>
#include "D2R/Allocator.h"

// The shared pointer's control block.
struct RefCount
{
    virtual ~RefCount() {}                  // 0x00000001400784A0
    virtual int Slot1() = 0;
    virtual void Destroy() = 0;
    virtual void DeleteThis() = 0;
    std::atomic<long> nUses{ 1 };           // 0x08
    std::atomic<long> nWeaks{ 1 };          // 0x0C

    // Adds a user unless the last one is gone.
    bool AddUse()
    {
        long n;
        do
        {
            n = nUses.load();
            if (n == 0)
                return false;
        } while (!nUses.compare_exchange_strong(n, n + 1));
        return true;
    }
    void Release()
    {
        if (nUses.fetch_sub(1) == 1)
        {
            Destroy();
            if (nWeaks.fetch_sub(1) - 1 == 0)
                DeleteThis();
        }
    }
};
template<class T> struct SharedPtr
{
    T* pObject = nullptr;                   // 0x00
    RefCount* pRep = nullptr;               // 0x08

    SharedPtr() {}
    SharedPtr(T* p, RefCount* pCount) : pObject(p), pRep(pCount) {}
    SharedPtr(SharedPtr&& tOther);          // never called: the results are built in place
    __forceinline ~SharedPtr()
    {
        if (pRep)
            pRep->Release();
    }
    void Set(T* p, RefCount* pCount)
    {
        pObject = p;
        // Read through a pointer, as the assignment at 0x1401ADFB0 does: the object is then stored before the old count is read.
        RefCount* const* const ppRep = &pRep;
        RefCount* const pOld = *ppRep;
        pRep = pCount;
        if (pOld)
            pOld->Release();
    }
    SharedPtr& operator=(SharedPtr&& tOther)
    {
        T* const p = tOther.pObject;
        RefCount* const pCount = tOther.pRep;
        tOther.pObject = nullptr;
        tOther.pRep = nullptr;
        pObject = p;
        RefCount* const pOld = pRep;
        pRep = pCount;
        if (pOld)
            pOld->Release();
        return *this;
    }
};


// A reference that doesn't keep its object; Lock makes one that does.
template<class T> struct WeakPtr
{
    T* pObject = nullptr;                   // 0x00
    RefCount* pRep = nullptr;               // 0x08

    ~WeakPtr();
    WeakPtr& operator=(const SharedPtr<T>& tOther)
    {
        T* const p = tOther.pObject;
        RefCount* const pCount = tOther.pRep;
        if (pCount)
            pCount->nWeaks.fetch_add(1);
        pObject = p;
        RefCount* const pOld = pRep;
        pRep = pCount;
        if (pOld && pOld->nWeaks.fetch_sub(1) == 1)
            pOld->DeleteThis();
        return *this;
    }
    SharedPtr<T> Lock() const
    {
        SharedPtr<T> tShared;
        tShared.pRep = pRep;
        if (tShared.pRep && !tShared.pRep->AddUse())
            tShared.pRep = nullptr;
        if (tShared.pRep)
            tShared.pObject = pObject;
        return tShared;
    }
};
struct SoundEntry;
struct SoundFile;
struct SoundData
{
    char unk0x00[0x10];
    SoundFile* pFile;                       // 0x10
};
struct Handle_1401ADFB0
{
    void* pObject;                          // 0x00
    void* pControl;                         // 0x08
    Handle_1401ADFB0& operator=(const Handle_1401ADFB0& tOther);   // 0x00000001401ADFB0
};
struct Owner_140D593E0;
struct Entry
{
    WeakPtr<Owner_140D593E0> tOwner;        // 0x00
    SharedPtr<SoundEntry> tSource;          // 0x10
    SharedPtr<SoundData> tData;             // 0x20
};
struct EntryCount : RefCount
{
    // The object's memory; Destroy ends it, not the block's own destructor.
    union Storage
    {
        Entry tEntry;

        Storage() : tEntry() {}
        ~Storage() {}
    } tStorage;                             // 0x10

    EntryCount() {}
    int Slot1() override;                   // 0x0000000140087430
    void Destroy() override;                // 0x0000000140D57C10
    void DeleteThis() override;             // 0x0000000140087400
};
SharedPtr<SoundEntry> sub_0000000140D5F3C0();   // 0x0000000140D5F3C0

struct Owner_140D593E0
{
    char unk0x00[8];
    WeakPtr<Owner_140D593E0> tSelf;         // 0x08
};

// Makes a sound that plays a loaded file, its settings all at their defaults.
// 0x0000000140D5B4A0
bool sub_0000000140D5B4A0(Owner_140D593E0* pOwner, SharedPtr<Entry>* pResult, SharedPtr<SoundData> tData)
{
    if (!tData.pObject)
        return false;
    if (!tData.pObject->pFile)
        return false;
    void* const pMemory = GetAllocator()->Allocate(sizeof(EntryCount), 0x10);
    EntryCount* pCount;
    if (!pMemory)
        pCount = nullptr;
    else
        pCount = new (pMemory) EntryCount();
    pResult->Set(&pCount->tStorage.tEntry, pCount);
    pResult->pObject->tOwner = pOwner->tSelf.Lock();
    pResult->pObject->tSource = sub_0000000140D5F3C0();
    reinterpret_cast<Handle_1401ADFB0&>(pResult->pObject->tData) = reinterpret_cast<const Handle_1401ADFB0&>(tData);
    return true;
}
