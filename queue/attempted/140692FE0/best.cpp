#include <intrin.h>
#include <new>
#include <iso646.h>
#include "D2R/Allocator.h"

struct Target_140692FE0;

// A shared object's reference counts.
struct __declspec(novtable) RefCount_140692FE0
{
    RefCount_140692FE0() : nUses(1), nWeaks(1) {}
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
    virtual int GetDeleter() = 0;
    virtual void Destroy() = 0;
    virtual void DeleteThis() = 0;

    long volatile nUses; // 0x08
    long volatile nWeaks; // 0x0C

    bool AddRefIfUsed()
    {
        int nCount;
        do
        {
            nCount = nUses;
            if (nCount == 0)
                return false;
        } while (_InterlockedCompareExchange(&nUses, nCount + 1, nCount) != nCount);
        return true;
    }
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

struct Shared_140692FE0
{
    Target_140692FE0* pObject; // 0x00
    RefCount_140692FE0* pRep; // 0x08

    Shared_140692FE0() : pObject(nullptr), pRep(nullptr) {}
    Shared_140692FE0(Target_140692FE0* p, RefCount_140692FE0* r, int) : pObject(nullptr), pRep(nullptr)
    {
        if (r && r->AddRefIfUsed())
        {
            pObject = p;
            pRep = r;
        }
    }
    Shared_140692FE0(Shared_140692FE0&& t) : pObject(t.pObject), pRep(t.pRep)
    {
        t.pRep = nullptr;
        t.pObject = nullptr;
    }
    Shared_140692FE0(const Shared_140692FE0& t) : pObject(t.pObject), pRep(t.pRep)
    {
        if (pRep && !pRep->AddRefIfUsedOnce())
            pObject = nullptr;
    }
    ~Shared_140692FE0()
    {
        if (pRep)
            pRep->Release();
    }
};

struct Hash_140692FE0
{
    unsigned long long n;
    Hash_140692FE0() {}
    Hash_140692FE0(const Hash_140692FE0& t) : n(t.n) {}
};
struct Vector3_140692FE0
{
    float x;
    float y;
    float z;
};
struct Array_140692FE0
{
    void* pData;                            // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nMax;                // 0x10
    Array_140692FE0() : pData(nullptr), nCount(0), nMax(0) {}
};

// The shared part of every component of a definition: the hash of its name and the values set for it.
struct Component_140692FE0   // vtable 0x000000014165B6A8
{
    __forceinline Component_140692FE0(const unsigned long long nHash, Vector3_140692FE0 tNew)  { nNameHash = nHash; tOffset = tNew; }
    virtual void* DeletingDestructor(unsigned int nFlags);   // 0x000000014066C940
    virtual void Slot1();   // 0x000000014066C920
    virtual void Slot2();   // 0x0000000140676750

    unsigned long long nNameHash;                 // 0x08
    Array_140692FE0 tValues;                        // 0x10
    Vector3_140692FE0 tOffset;                      // 0x28
};
struct Model_140692FE0 : Component_140692FE0   // vtable 0x000000014165B780
{
    __forceinline Model_140692FE0(const unsigned long long nHash, const Vector3_140692FE0& tNew, Shared_140692FE0 t, unsigned int n) : Component_140692FE0(nHash, tNew), tTarget(t), nModel(n) {}
    void* DeletingDestructor(unsigned int nFlags) override;   // 0x00000001406923E0
    void Slot1() override;   // 0x000000014066C920

    Shared_140692FE0 tTarget;                       // 0x38
    unsigned int nModel;                    // 0x48
    unsigned int nEntity = 0xFFFFF;         // 0x4C
};
struct Block_140692FE0 : RefCount_140692FE0   // vtable 0x0000000141645AF8
{
    __forceinline Block_140692FE0(const unsigned long long& nHash, const Vector3_140692FE0& tNew, Shared_140692FE0&& t, const unsigned int& n) : tModel(nHash, tNew, static_cast<Shared_140692FE0&&>(t), n) {}
    void* DeletingDestructor(unsigned int nFlags) override;   // 0x000000014006E660
    int GetDeleter() override;    // 0x0000000140078600
    void Destroy() override;      // 0x00000001400785F0
    void DeleteThis() override;   // 0x00000001400785D0

    Model_140692FE0 tModel;                         // 0x10
};
struct SharedModel_140692FE0
{
    Model_140692FE0* pObject;                       // 0x00
    RefCount_140692FE0* pRep;                       // 0x08

    SharedModel_140692FE0(Model_140692FE0* p, RefCount_140692FE0* r) : pObject(p), pRep(r) {}
    SharedModel_140692FE0(const SharedModel_140692FE0& t) : pObject(t.pObject), pRep(t.pRep)
    {
        if (pRep && !pRep->AddRefIfUsedOnce())
            pObject = nullptr;
    }
    ~SharedModel_140692FE0()
    {
        if (pRep)
            pRep->Release();
    }
};
// A mesh that may be missing.
struct Optional_140692FE0
{
    void* pValue;                           // 0x00
    bool bHasValue;                         // 0x08

    Optional_140692FE0(const Optional_140692FE0& t) : bHasValue(t.bHasValue) { if (bHasValue) pValue = t.pValue; }
    ~Optional_140692FE0() { bHasValue = false; }
};
bool sub_00000001400979B0(const void* p);   // 0x00000001400979B0
struct Definition_140692FE0
{
    char pad00[0x158];
    Target_140692FE0* pSelf;                        // 0x158
    RefCount_140692FE0* pSelfRep;                   // 0x160

    Shared_140692FE0 Lock() const { Shared_140692FE0 t; RefCount_140692FE0* const p = pSelfRep; if (p and p->AddRefIfUsed()) { t.pObject = pSelf; t.pRep = p; } return t; } 
    void sub_0000000140676420(SharedModel_140692FE0 tModel, bool (*pfn)(const void*), void* p);   // 0x0000000140676420
    void sub_0000000140693240(const SharedModel_140692FE0& tModel, void* p, Optional_140692FE0 tMesh);   // 0x0000000140693240
    SharedModel_140692FE0 sub_0000000140692FE0(const unsigned long long nHash, const Vector3_140692FE0& tOffset, void* pUnk, unsigned int nModel, Optional_140692FE0 tMesh);
};
__forceinline SharedModel_140692FE0 MakeModel(const unsigned long long& nHash, const Vector3_140692FE0& tOffset, Shared_140692FE0&& t, const unsigned int& nModel)
{
    void* const pMemory = GetAllocator()->Allocate(sizeof(Block_140692FE0), 16);
    Block_140692FE0* const pBlock = !pMemory ? nullptr : new (pMemory) Block_140692FE0(nHash, tOffset, static_cast<Shared_140692FE0&&>(t), nModel);
    return SharedModel_140692FE0(&pBlock->tModel, pBlock);
}

// Makes a model component by its name's hash, adds it to the definition and gives it its mesh if there is one.
// 0x0000000140692FE0
SharedModel_140692FE0 Definition_140692FE0::sub_0000000140692FE0(const unsigned long long nHash, const Vector3_140692FE0& tOffset, void* pUnk, unsigned int nModel, Optional_140692FE0 tMesh)
{
    SharedModel_140692FE0 tModel = MakeModel(nHash, tOffset, Lock(), nModel);
    sub_0000000140676420(tModel, sub_00000001400979B0, nullptr);
    sub_0000000140693240(tModel, nullptr, tMesh);
    return tModel;
}
