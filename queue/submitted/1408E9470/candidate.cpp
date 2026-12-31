#include <intrin.h>
#include <new>
#include "D2R/Allocator.h"

struct Target_1408E9470;

// A shared object's reference counts.
struct __declspec(novtable) RefCount_1408E9470
{
    RefCount_1408E9470() : nUses(1), nWeaks(1) {}
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
    virtual int GetDeleter() = 0;
    virtual void Destroy() = 0;
    virtual void DeleteThis() = 0;

    long volatile nUses; // 0x08
    long volatile nWeaks; // 0x0C

    bool AddRefIfUsedOnce()
    {
        int nCount = nUses;
        while (nCount != 0)
        {
            const int nOld = _InterlockedCompareExchange(&nUses, nCount + 1, nCount);
            if (nOld == nCount)
                return true;
            nCount = nOld;
        }
        return false;
    }
    void Release()
    {
        if (_InterlockedExchangeAdd(&nUses, -1) == 1)
        {
            Destroy();
            const int nLeft = _InterlockedExchangeAdd(&nWeaks, -1);
            if (nLeft - 1 == 0)
                DeleteThis();
        }
    }
};

struct Shared_1408E9470
{
    Target_1408E9470* pObject; // 0x00
    RefCount_1408E9470* pRep; // 0x08

    Shared_1408E9470(Shared_1408E9470&& t) : pObject(t.pObject), pRep(t.pRep)
    {
        t.pRep = nullptr;
        t.pObject = nullptr;
    }
    Shared_1408E9470(const Shared_1408E9470& t) : pObject(t.pObject), pRep(t.pRep)
    {
        if (pRep && !pRep->AddRefIfUsedOnce())
            pObject = nullptr;
    }
    ~Shared_1408E9470()
    {
        if (pRep)
            pRep->Release();
    }
};

// The hash of a component's name.
struct Hash_1408E9470
{
    unsigned long long n;
    Hash_1408E9470() {}
    Hash_1408E9470(const Hash_1408E9470& t) : n(t.n) {}
};
struct Vector3_1408E9470
{
    float x;
    float y;
    float z;
};
struct Array_1408E9470
{
    void* pData; // 0x00
    unsigned long long nCount; // 0x08
    unsigned long long nMax; // 0x10
    Array_1408E9470() : pData(nullptr), nCount(0), nMax(0) {}
};
extern const Vector3_1408E9470 g_0000000141577C60;   // 0x0000000141577C60

// The shared part of every component of a definition: the hash of its name and the values set for it.
struct Component_1408E9470   // vtable 0x000000014165B6A8
{
    __forceinline explicit Component_1408E9470(const Hash_1408E9470 nHash) 
    {
        nNameHash = nHash;
        tOffset = g_0000000141577C60;
    }
    virtual void* DeletingDestructor(unsigned int nFlags);   // 0x000000014066C940
    virtual void Slot1();   // 0x000000014066C920
    virtual void Slot2();   // 0x0000000140676750

    Hash_1408E9470 nNameHash; // 0x08
    Array_1408E9470 tValues; // 0x10
    Vector3_1408E9470 tOffset; // 0x28
};
struct Reference_1408E9470 : Component_1408E9470   // vtable 0x000000014165B988
{
    __forceinline Reference_1408E9470(Shared_1408E9470 t, const Hash_1408E9470 nHash) : Component_1408E9470(nHash), tTarget(t) {}
    void* DeletingDestructor(unsigned int nFlags) override;   // 0x000000014069B0B0

    Shared_1408E9470 tTarget; // 0x38
    unsigned int nMask = 0xFFFFF; // 0x48
};
struct Block_1408E9470 : RefCount_1408E9470   // vtable 0x0000000141645AF8
{
    __forceinline Block_1408E9470(const Hash_1408E9470& nHash, Shared_1408E9470&& t) : tReference(static_cast<Shared_1408E9470&&>(t), nHash) {}
    void* DeletingDestructor(unsigned int nFlags) override;   // 0x000000014006E660
    int GetDeleter() override;    // 0x0000000140078600
    void Destroy() override;      // 0x00000001400785F0
    void DeleteThis() override;   // 0x00000001400785D0

    Reference_1408E9470 tReference; // 0x10
};
struct SharedReference_1408E9470
{
    Reference_1408E9470* pObject; // 0x00
    RefCount_1408E9470* pRep; // 0x08
    SharedReference_1408E9470(Reference_1408E9470* p, RefCount_1408E9470* r) : pObject(p), pRep(r) {}
};

// Makes a shared reference component by its name's hash that points to the given target.
// 0x00000001408E9470
SharedReference_1408E9470 sub_00000001408E9470(Shared_1408E9470&& tTarget, const Hash_1408E9470& nHash)
{
    void* const pMemory = GetAllocator()->Allocate(sizeof(Block_1408E9470), 16);
    Block_1408E9470* const pBlock = !pMemory ? nullptr : new (pMemory) Block_1408E9470(nHash, static_cast<Shared_1408E9470&&>(tTarget));
    return SharedReference_1408E9470(&pBlock->tReference, pBlock);
}
