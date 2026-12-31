#include <intrin.h>
#include <new>
#include "D2R/Allocator.h"

struct Target_14069B4C0;

// A shared object's reference counts.
struct __declspec(novtable) RefCount_14069B4C0
{
    RefCount_14069B4C0() : nUses(1), nWeaks(1) {}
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

struct Shared_14069B4C0
{
    Target_14069B4C0* pObject; // 0x00
    RefCount_14069B4C0* pRep; // 0x08

    Shared_14069B4C0(Shared_14069B4C0&& t) : pObject(t.pObject), pRep(t.pRep)
    {
        t.pRep = nullptr;
        t.pObject = nullptr;
    }
    Shared_14069B4C0(const Shared_14069B4C0& t) : pObject(t.pObject), pRep(t.pRep)
    {
        if (pRep && !pRep->AddRefIfUsedOnce())
            pObject = nullptr;
    }
    ~Shared_14069B4C0()
    {
        if (pRep)
            pRep->Release();
    }
};

// The hash of a component's name.
struct Hash_14069B4C0
{
    unsigned long long n;
    Hash_14069B4C0() {}
    Hash_14069B4C0(const Hash_14069B4C0& t) : n(t.n) {}
};
struct Vector3_14069B4C0
{
    float x;
    float y;
    float z;
};
struct Array_14069B4C0
{
    void* pData; // 0x00
    unsigned long long nCount; // 0x08
    unsigned long long nMax; // 0x10
    Array_14069B4C0() { pData = nullptr; nCount = 0; nMax = 0; }
};
extern const Vector3_14069B4C0 g_0000000141577C60;   // 0x0000000141577C60

// The shared part of every component of a definition: the hash of its name and the values set for it.
struct Component_14069B4C0   // vtable 0x000000014165B6A8
{
    __forceinline explicit Component_14069B4C0(const Hash_14069B4C0 nHash) 
    {
        nNameHash = nHash;
        tOffset = g_0000000141577C60;
    }
    virtual void* DeletingDestructor(unsigned int nFlags);   // 0x000000014066C940
    virtual void Slot1();   // 0x000000014066C920
    virtual void Slot2();   // 0x0000000140676750

    Hash_14069B4C0 nNameHash; // 0x08
    Array_14069B4C0 tValues; // 0x10
    Vector3_14069B4C0 tOffset; // 0x28
};
struct Reference_14069B4C0 : Component_14069B4C0   // vtable 0x000000014165B988
{
    __forceinline Reference_14069B4C0(Shared_14069B4C0 t, const Hash_14069B4C0 nHash) : Component_14069B4C0(nHash), tTarget(t) {}
    void* DeletingDestructor(unsigned int nFlags) override;   // 0x000000014069B0B0

    Shared_14069B4C0 tTarget; // 0x38
    void* pUnk48 = nullptr; // 0x48
};
struct Block_14069B4C0 : RefCount_14069B4C0   // vtable 0x0000000141645AF8
{
    __forceinline Block_14069B4C0(const Hash_14069B4C0& nHash, Shared_14069B4C0&& t) : tReference(static_cast<Shared_14069B4C0&&>(t), nHash) {}
    void* DeletingDestructor(unsigned int nFlags) override;   // 0x000000014006E660
    int GetDeleter() override;    // 0x0000000140078600
    void Destroy() override;      // 0x00000001400785F0
    void DeleteThis() override;   // 0x00000001400785D0

    Reference_14069B4C0 tReference; // 0x10
};
struct SharedReference_14069B4C0
{
    Reference_14069B4C0* pObject; // 0x00
    RefCount_14069B4C0* pRep; // 0x08
    SharedReference_14069B4C0(Reference_14069B4C0* p, RefCount_14069B4C0* r) : pObject(p), pRep(r) {}
};

// Makes a shared component by its name's hash that points to the given target.
// 0x000000014069B4C0
SharedReference_14069B4C0 sub_000000014069B4C0(Shared_14069B4C0&& tTarget, const Hash_14069B4C0& nHash)
{
    void* const pMemory = GetAllocator()->Allocate(sizeof(Block_14069B4C0), 16);
    Block_14069B4C0* const pBlock = !pMemory ? nullptr : new (pMemory) Block_14069B4C0(nHash, static_cast<Shared_14069B4C0&&>(tTarget));
    return SharedReference_14069B4C0(&pBlock->tReference, pBlock);
}
