// iblis: std:c++17
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nNew, long nOld);
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedCompareExchange, _InterlockedExchangeAdd)

// The reference counts of a shared object.
class __declspec(novtable) RefCount_140500F80
{
public:
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
    virtual int GetDeleter() = 0;
    virtual void Destroy() = 0;
    virtual void DeleteThis() = 0;

    long nUses; // 0x08
    long nWeaks;   // 0x0C

    bool IncrementIfNonZero()
    {
        long nCount = nUses;
        while (nCount != 0)
        {
            const long nSeen = _InterlockedCompareExchange(&nUses, nCount + 1, nCount);
            if (nSeen == nCount)
                return true;
            nCount = nSeen;
        }
        return false;
    }
    bool DecUses() { return _InterlockedExchangeAdd(&nUses, -1) == 1; }
    void AddWeak() { _InterlockedExchangeAdd(&nWeaks, 1); }
    void ReleaseWeak()
    {
        if (_InterlockedExchangeAdd(&nWeaks, -1) == 1)
            DeleteThis();
    }
    void Release()
    {
        if (_InterlockedExchangeAdd(&nUses, -1) == 1)
        {
            Destroy();
            if (_InterlockedExchangeAdd(&nWeaks, -1) == 1)
                DeleteThis();
        }
    }
};

template <class T> struct SharedRef_140500F80
{
    T* pObject;            // 0x00
    RefCount_140500F80* pRefCount;   // 0x08

    SharedRef_140500F80() : pObject(nullptr), pRefCount(nullptr) {}
    SharedRef_140500F80(T* p, RefCount_140500F80* c) : pObject(p), pRefCount(c) {}
    SharedRef_140500F80(const SharedRef_140500F80& o) : pObject(o.pObject), pRefCount(o.pRefCount)
    {
        if (pRefCount && !pRefCount->IncrementIfNonZero())
            pObject = nullptr;
    }
    SharedRef_140500F80(SharedRef_140500F80&& o) : pObject(o.pObject), pRefCount(o.pRefCount)
    {
        o.pObject = nullptr;
        o.pRefCount = nullptr;
    }
    T* operator->() const { return pObject; }
    struct Pair { T* p; RefCount_140500F80* c; };
    template <class V> static V* Exchange(V*& r) { V* const p = r; r = nullptr; return p; }
    void Reset() { RefCount_140500F80* const pOld = pRefCount; pRefCount = nullptr; pObject = nullptr; if (pOld) pOld->Release(); }
    void Reset2() { SharedRef_140500F80 t; T* p = pObject; pObject = t.pObject; t.pObject = p; RefCount_140500F80* c = pRefCount; pRefCount = t.pRefCount; t.pRefCount = c; }
    template <class U> __forceinline SharedRef_140500F80& operator=(U&& o)
    {
        T* const& p = o.pObject;
        RefCount_140500F80* const pOld = pRefCount;
        RefCount_140500F80* const c = o.pRefCount;
        pObject = p;
        pRefCount = c;
        o.pObject = nullptr;
        o.pRefCount = nullptr;
        if (pOld)
            pOld->Release();
        return *this;
    }
    ~SharedRef_140500F80()
    {
        if (pRefCount && _InterlockedExchangeAdd(&pRefCount->nUses, -1) - 1 == 0)
        {
            RefCount_140500F80* const p = pRefCount;
            p->Destroy();
            const int nLeft = _InterlockedExchangeAdd(&p->nWeaks, -1);
            if (nLeft - 1 == 0)
                pRefCount->DeleteThis();
        } 
    }
};

template <class T> struct ResultRef_140500F80
{
    T* pObject;            // 0x00
    RefCount_140500F80* pRefCount;   // 0x08
    ~ResultRef_140500F80() { RefCount_140500F80* const p = pRefCount; if (p) p->Release(); }
};
struct Handle_14089E520
{
    void* pObject;                          // 0x00
    RefCount_140500F80* pRep;               // 0x08

    Handle_14089E520() {}
    ~Handle_14089E520()
    {
        if (pRep)
            pRep->Release();
    }
};
#include <xmmintrin.h>
enum class Entity : unsigned int {};
struct Animation_140500F80
{
    char a00[0xA8];
    Entity nEntity;                            // 0xA8
};
typedef SharedRef_140500F80<Animation_140500F80> AnimationRef_140500F80;
struct Registry_140511600;
struct Source_140500F80;
struct Component_1404DD630
{
    void* p00;                                 // 0x00
    Source_140500F80* pSource;                         // 0x08
};
Component_1404DD630* sub_00000001404DD630(Registry_140511600* pRegistry, Entity nEntity);   // 0x00000001404DD630
struct Registry_140500F80
{
    char a00[0x30];
    Entity* pEntities;                         // 0x30
    Entity* pEntitiesEnd;                      // 0x38

    bool IsValid(const Entity nEntity) const
    {
        const unsigned int nIndex = (unsigned int)nEntity & 0xFFFFF;
        return nIndex < (unsigned long long)(pEntitiesEnd - pEntities) && pEntities[nIndex] == nEntity;
    }
};
void* sub_000000014066B4D0();   // 0x000000014066B4D0
struct Matrix_140500F80
{
    __m128 r0, r1, r2, r3;
};
inline Matrix_140500F80 Identity() { Matrix_140500F80 m; m.r0 = _mm_setr_ps(1.0f, 0.0f, 0.0f, 0.0f); m.r1 = _mm_setr_ps(0.0f, 1.0f, 0.0f, 0.0f); m.r2 = _mm_setr_ps(0.0f, 0.0f, 1.0f, 0.0f); m.r3 = _mm_setr_ps(0.0f, 0.0f, 0.0f, 1.0f); return m; }
struct Owner_1404EB430
{
    // The last argument is one that the callee never reads; its value is not known.
    AnimationRef_140500F80 sub_00000001404EB430(unsigned long long nId, bool bFilter);   // 0x00000001404EB430
    // iblis: differs the handle under the name of this unit's shared reference
    ResultRef_140500F80<Animation_140500F80> sub_00000001404E85F0(void* pRegistry, const AnimationRef_140500F80& tAnimation, Source_140500F80* pSource, bool bOther);   // 0x00000001404E85F0
    bool sub_00000001404F0D50(unsigned char nComponent, AnimationRef_140500F80 tItem, AnimationRef_140500F80 tAnimation, void* p4, void* p5, Matrix_140500F80 tMatrix, int n7);   // 0x00000001404F0D50
};
// The function object that is called for each body part with the id of what is on it.
struct Visitor_140500F80
{
    Owner_1404EB430* pOwner;                   // 0x00
    const bool* pbCopy;                        // 0x08
    void* const* ppRegistry;                   // 0x10
    const AnimationRef_140500F80* pAnimation;          // 0x18
    const bool* pbOther;                       // 0x20

    void sub_0000000140500F80(unsigned char nComponent, unsigned long long& nId) const;
};

// Puts the animation of an id on a body part, a copy of it when asked for, and clears the id when that fails.
// 0x0000000140500F80
__declspec(safebuffers) void Visitor_140500F80::sub_0000000140500F80(unsigned char nComponent, unsigned long long& nId) const
{
    AnimationRef_140500F80 t = pOwner->sub_00000001404EB430(nId, true);
    if (*pbCopy && t.pObject)
    {
        const Entity nEntity = t.pObject->nEntity;
        Registry_140500F80* const pRegistry = static_cast<Registry_140500F80*>(sub_000000014066B4D0());
        Component_1404DD630* const p = pRegistry->IsValid(nEntity) ? sub_00000001404DD630(reinterpret_cast<Registry_140511600*>(pRegistry), nEntity) : nullptr;
        if (p && p->pSource)
            t = pOwner->sub_00000001404E85F0(*ppRegistry, *pAnimation, p->pSource, *pbOther);
        else
            t.Reset();
    }
    if (!pOwner->sub_00000001404F0D50(nComponent, t, *pAnimation, nullptr, nullptr, Identity(), 0))
        nId = 0;
}
