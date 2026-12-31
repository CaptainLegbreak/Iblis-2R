#include <intrin.h>
#include <new>
#include "D2R/Allocator.h"

struct Target_140698EE0;

// A shared object's reference counts.
struct __declspec(novtable) RefCount_140698EE0
{
    RefCount_140698EE0() : nUses(1), nWeaks(1) {}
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

struct Shared_140698EE0
{
    Target_140698EE0* pObject; // 0x00
    RefCount_140698EE0* pRep; // 0x08

    Shared_140698EE0(Shared_140698EE0&& t) : pObject(t.pObject), pRep(t.pRep)
    {
        t.pRep = nullptr;
        t.pObject = nullptr;
    }
    Shared_140698EE0(const Shared_140698EE0& t) : pObject(t.pObject), pRep(t.pRep)
    {
        if (pRep && !pRep->AddRefIfUsedOnce())
            pObject = nullptr;
    }
    ~Shared_140698EE0()
    {
        if (pRep)
            pRep->Release();
    }
};

// The hash of a component's name.
struct Hash_140698EE0
{
    unsigned long long n;
    Hash_140698EE0() {}
    Hash_140698EE0(const Hash_140698EE0& t) : n(t.n) {}
};
struct Vector3_140698EE0
{
    float x;
    float y;
    float z;
};
struct Array_140698EE0
{
    void* pData; // 0x00
    unsigned long long nCount; // 0x08
    unsigned long long nMax; // 0x10
    Array_140698EE0() { pData = nullptr; nCount = 0; nMax = 0; }
};
extern const Vector3_140698EE0 g_0000000141577C60;   // 0x0000000141577C60

// The shared part of every component of a definition: the hash of its name and the values set for it.
struct Component_140698EE0   // vtable 0x000000014165B6A8
{
    __forceinline explicit Component_140698EE0(const Hash_140698EE0 nHash) 
    {
        nNameHash = nHash;
        tOffset = g_0000000141577C60;
    }
    virtual void* DeletingDestructor(unsigned int nFlags);   // 0x000000014066C940
    virtual void Slot1();   // 0x000000014066C920
    virtual void Slot2();   // 0x0000000140676750

    Hash_140698EE0 nNameHash; // 0x08
    Array_140698EE0 tValues; // 0x10
    Vector3_140698EE0 tOffset; // 0x28
};
// The settings the component is made with.
struct Settings_140698EE0
{
    float aUnk00[0x18]; // 0x00
};
struct Offset_140698EE0
{
    float x; // 0x00
    float y; // 0x04
};
// An offset that may be missing.
struct Optional_140698EE0
{
    Offset_140698EE0 tValue; // 0x00
    bool bHasValue; // 0x08

    static Optional_140698EE0 None()
    {
        Optional_140698EE0 t;
        t.bHasValue = false;
        return t;
    }
    Optional_140698EE0() {}
    ~Optional_140698EE0() { bHasValue = false; }
};
struct Source_140698EE0
{
    void* pObject; // 0x00
    RefCount_140698EE0* pRep; // 0x08

    Source_140698EE0() : pObject(nullptr), pRep(nullptr) {}
};
// An array with room for four elements in place.
struct Items_140698EE0
{
    int* pData; // 0x00
    unsigned long long nCount; // 0x08
    unsigned long long nMax; // 0x10
    int aBuffer[4]; // 0x18

    Items_140698EE0() : pData(aBuffer), nCount(0), nMax(0x8000000000000004ull) {}
};
struct Range_140698EE0
{
    unsigned int nFirst; // 0x00
    unsigned int nLast; // 0x04
};
struct Reference_140698EE0 : Component_140698EE0   // vtable 0x000000014165B908
{
    __forceinline Reference_140698EE0(Shared_140698EE0 t, const Settings_140698EE0& tNew, const Hash_140698EE0 nHash) : Component_140698EE0(nHash), tTarget(t), tSettings(tNew) {}
    void* DeletingDestructor(unsigned int nFlags) override;   // 0x0000000140696D30
    void Slot1() override;   // 0x0000000140698830

    Shared_140698EE0 tTarget; // 0x38
    Settings_140698EE0 tSettings; // 0x48
    unsigned int nEntity = 0xFFFFF; // 0xA8
    Range_140698EE0 tRange = { 0xFFFFFFFF, 0xFFFFFFFF }; // 0xAC
    Optional_140698EE0 tScreenOffset = Optional_140698EE0::None(); // 0xB4
    Source_140698EE0 tSource; // 0xC0
    Items_140698EE0 tItems; // 0xD0
    int nUnkF8 = 0; // 0xF8
    Offset_140698EE0 tUnkFC = {}; // 0xFC
};
struct Block_140698EE0 : RefCount_140698EE0   // vtable 0x0000000141645AF8
{
    __forceinline Block_140698EE0(const Hash_140698EE0& nHash, const Settings_140698EE0& tNew, Shared_140698EE0&& t) : tReference(static_cast<Shared_140698EE0&&>(t), tNew, nHash) {}
    void* DeletingDestructor(unsigned int nFlags) override;   // 0x000000014006E660
    int GetDeleter() override;    // 0x0000000140078600
    void Destroy() override;      // 0x00000001400785F0
    void DeleteThis() override;   // 0x00000001400785D0

    Reference_140698EE0 tReference; // 0x10
};
struct SharedReference_140698EE0
{
    Reference_140698EE0* pObject; // 0x00
    RefCount_140698EE0* pRep; // 0x08
    SharedReference_140698EE0(Reference_140698EE0* p, RefCount_140698EE0* r) : pObject(p), pRep(r) {}
};

// Makes a shared component by its name's hash with its settings and the registry it belongs to.
// 0x0000000140698EE0
SharedReference_140698EE0 sub_0000000140698EE0(Shared_140698EE0&& tTarget, const Settings_140698EE0& tSettings, const Hash_140698EE0& nHash)
{
    void* const pMemory = GetAllocator()->Allocate(sizeof(Block_140698EE0), 16);
    Block_140698EE0* const pBlock = !pMemory ? nullptr : new (pMemory) Block_140698EE0(nHash, tSettings, static_cast<Shared_140698EE0&&>(tTarget));
    return SharedReference_140698EE0(&pBlock->tReference, pBlock);
}
