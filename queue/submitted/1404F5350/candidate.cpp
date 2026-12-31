// iblis: std:c++17
// Puts a unit's model where the unit stands now: the placement of its entities, the moved flags of their models, and the
// sounds that belong to the unit.
#include <xmmintrin.h>
#include <emmintrin.h>
#include <algorithm>
#include <atomic>
#include <cstdint>
#include <tuple>
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nNew, long nOld);
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedCompareExchange, _InterlockedExchangeAdd)
// The reference counts of a shared object.
class __declspec(novtable) RefCount_1404F5350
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

template <class T> struct SharedRef_1404F5350
{
    T* pObject;            // 0x00
    RefCount_1404F5350* pRefCount;   // 0x08

    SharedRef_1404F5350() : pObject(nullptr), pRefCount(nullptr) {}
    SharedRef_1404F5350(T* p, RefCount_1404F5350* c) : pObject(p), pRefCount(c) {}
    SharedRef_1404F5350(const SharedRef_1404F5350& o) : pObject(o.pObject), pRefCount(o.pRefCount)
    {
        if (pRefCount && !pRefCount->IncrementIfNonZero())
            pObject = nullptr;
    }
    SharedRef_1404F5350(SharedRef_1404F5350&& o) : pObject(o.pObject), pRefCount(o.pRefCount)
    {
        o.pObject = nullptr;
        o.pRefCount = nullptr;
    }
    ~SharedRef_1404F5350()
    {
        if (pRefCount && _InterlockedExchangeAdd(&pRefCount->nUses, -1) == 1)
        {
            RefCount_1404F5350* const p = pRefCount;
            p->Destroy();
            const int nLeft = _InterlockedExchangeAdd(&p->nWeaks, -1);
            if (nLeft - 1 == 0)
                pRefCount->DeleteThis();
        }
    }
    void Swap(SharedRef_1404F5350& o)
    {
        T* p = pObject;
        pObject = o.pObject;
        o.pObject = p;
        RefCount_1404F5350* c = pRefCount;
        pRefCount = o.pRefCount;
        o.pRefCount = c;
    }
    SharedRef_1404F5350& operator=(SharedRef_1404F5350&& o)
    {
        SharedRef_1404F5350 t(static_cast<SharedRef_1404F5350&&>(o));
        Swap(t);
        return *this;
    }
};

namespace entt { enum class entity : std::uint32_t; }
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

// What a model names of the entities it is made of.
struct Object_1404F5350
{
    char aUnknown00[0x10];
    const entt::entity* pEntities;          // 0x10
    unsigned long long nEntities;           // 0x18
    char aUnknown20[0x88];
    entt::entity nRoot;                     // 0xA8
};
typedef SharedRef_1404F5350<Object_1404F5350> Ref_1404F5350;
struct Handle_14089E520
{
    void* pObject;                          // 0x00
    RefCount_1404F5350* pRep;               // 0x08

    ~Handle_14089E520()
    {
        if (pRep)
            pRep->Release();
    }
};
struct SharedPtr_1400869B0;
__declspec(noalias) SharedPtr_1400869B0* sub_00000001400869B0(SharedPtr_1400869B0* pThis, SharedPtr_1400869B0* pOther);   // 0x00000001400869B0

struct Unit_1404F5350
{
    int nType;                              // 0x00
    char aUnknown04[0xD4];
    unsigned long long nModel;              // 0xD8
};
struct Point2_1404F5350 { float x, y; };
struct Point3_1404F5350 { float x, y, z; };
struct Vector3_1404F5350
{
    float x, y, z;
    Vector3_1404F5350() {}
    Vector3_1404F5350(float a, float b, float c) : x(a), y(b), z(c) {}
    operator const Point3_1404F5350&() const { return *(const Point3_1404F5350*)this; }
};
Point2_1404F5350 sub_00000001404DBDA0(Unit_1404F5350* pUnit);   // 0x00000001404DBDA0
float sub_0000000140236A90(Unit_1404F5350* pUnit);   // 0x0000000140236A90
// iblis: differs the same record under this unit's own type name
extern "C" float sinf(float fValue);   // 0x00000001414FDE70
extern "C" float cosf(float fValue);   // 0x00000001414FD970
#pragma function(sinf, cosf)

struct Quaternion_1404F5350
{
    float x, y, z, w;
};
struct Place_1404F5350 { Point3_1404F5350 tPlace; Quaternion_1404F5350 tRotation; };
inline Quaternion_1404F5350 FromAxisAngle(const Vector3_1404F5350& v, float fAngle)
{
    const float fHalf = fAngle * 0.5f;
    const float fSin = sinf(fHalf);
    return { v.x * fSin, v.y * fSin, v.z * fSin, cosf(fHalf) };
}
struct Ground_1404BC7C0
{
    Vector3_1404F5350 sub_00000001404BC7C0(Point2_1404F5350 tPlace, Unit_1404F5350* pUnit, bool bFlag);   // 0x00000001404BC7C0
};
struct Context_1404D6780
{
    char aUnknown00[0x18];
    Ground_1404BC7C0* p18;              // 0x18
};
Context_1404D6780* sub_00000001404D6780();   // 0x00000001404D6780
// iblis: differs the same record under this unit's own type name
struct Instance_14152C930;
Instance_14152C930* sub_00000001407EA880();   // 0x00000001407EA880

struct World_1404F5350
{
    char aUnknown00[0x88];
    std::atomic<bool> bChanged;             // 0x88
};
extern World_1404F5350* g_00000001418BE870;   // 0x00000001418BE870
// iblis: differs the same record under this unit's own type name

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);
struct Guard_1404F5350
{
    _RTL_SRWLOCK* pLock;
    __forceinline Guard_1404F5350(_RTL_SRWLOCK* p) : pLock(p) { AcquireSRWLockExclusive(p); }
    __forceinline ~Guard_1404F5350() { ReleaseSRWLockExclusive(pLock); }
};
struct Registry_1405A66C0
{
    char aUnknown00[0x138];
    _RTL_SRWLOCK tLock;                     // 0x138
};
Registry_1405A66C0* sub_00000001405A66C0();   // 0x00000001405A66C0

struct Transform_1406F1F50
{
    __m128 vPlace;                          // 0x00
    __m128 vRotation;                       // 0x10
    Transform_1406F1F50() {}
    Transform_1406F1F50(__m128 a, __m128 b) : vPlace(a), vRotation(b) {}
};
int sub_00000001406F1F50(unsigned long long nHandle, const Transform_1406F1F50* pTransform);   // 0x00000001406F1F50

// The placement as floats: a place and a rotation.
struct TransformF_1404F5350
{
    float x, y, z, w;
    float qx, qy, qz, qw;
    TransformF_1404F5350() {}
};
struct Physics_1404F5350
{
    unsigned long long nHandle;             // 0x00
    int aUnknown08[10];
};
struct Graphics_1404F5350
{
    char aUnknown00[0x344];
    bool bMoved;                            // 0x344
};
struct Mesh_1404F5350
{
    int aUnknown00[0x2E];
    Graphics_1404F5350** ppGraphics;        // 0xB8
    int aUnknownC0[4];
};
struct Root_1404F5350
{
    bool bMoved;                            // 0x00
    char aUnknown01[0xD7];
};
struct Emitter_1404F5350 { int aUnknown00[12]; };
struct Name_1404F5350 { int aUnknown00[3]; };
template <class T>
using Storage = typename entt::storage_traits<entt::entity, T>::storage_type;
struct Registry_140521BE0
{
    Storage<Physics_1404F5350>& Assure();   // 0x0000000140521BE0
};
struct Registry_140525150
{
    Storage<Mesh_1404F5350>& Assure();   // 0x0000000140525150
};
struct Registry_140523940
{
    Storage<Root_1404F5350>& sub_0000000140520BD0();   // 0x0000000140520BD0
};
struct Registry_1404DA110
{
    Storage<Emitter_1404F5350>& Assure();   // 0x00000001404DA110
};
struct Registry_140522F10
{
    Storage<Name_1404F5350>& Assure();   // 0x0000000140522F10
};

template <class T>
inline T* TryGet(Storage<T>& tPool, const entt::entity nEntity)
{
    return tPool.contains(nEntity) ? &tPool.get(nEntity) : nullptr;
}

struct Visit_140525360
{
    void* p00;                              // 0x00
    const Unit_1404F5350* pUnit;            // 0x08
    Point3_1404F5350 tPlace;                // 0x10
};
struct View_1404F5350
{
    std::tuple<Storage<Emitter_1404F5350>*, Storage<Name_1404F5350>*> pools;   // 0x00
    std::tuple<> filter;                                                       // 0x10
    const entt::basic_sparse_set<entt::entity>* view;                          // 0x18

    View_1404F5350(Storage<Emitter_1404F5350>& a, Storage<Name_1404F5350>& b) : pools{ &a, &b }, filter{}, view{ candidate() } {}
    const entt::basic_sparse_set<entt::entity>* candidate() const
    {
        return (std::min)({ static_cast<const entt::basic_sparse_set<entt::entity>*>(std::get<0>(pools)), static_cast<const entt::basic_sparse_set<entt::entity>*>(std::get<1>(pools)) },
                          [](const auto* lhs, const auto* rhs) { return lhs->size() < rhs->size(); });
    }
    void sub_0000000140525360(Visit_140525360 tVisit) const;   // 0x0000000140525360
};

struct Owner_1404EB430
{
    Handle_14089E520 sub_00000001404EB430(unsigned long long nId, bool bFilter);   // 0x00000001404EB430
    void sub_00000001404F5350(Unit_1404F5350* pUnit, void* pRegistry);
};

// 0x00000001404F5350
void Owner_1404EB430::sub_00000001404F5350(Unit_1404F5350* pUnit, void* pRegistry)
{
    g_00000001418BE870->bChanged = true;
    Ref_1404F5350 tObject;
    if (pUnit)
        sub_00000001400869B0((SharedPtr_1400869B0*)&tObject, (SharedPtr_1400869B0*)&(const Handle_14089E520&)sub_00000001404EB430(pUnit->nModel, true));

    const Point2_1404F5350 tXY = sub_00000001404DBDA0(pUnit);
    Point3_1404F5350 tPlace;
    tPlace = sub_00000001404D6780()->p18->sub_00000001404BC7C0(tXY, pUnit, false);
    Quaternion_1404F5350 tRotation;
    tRotation = FromAxisAngle({ 0.0f, 1.0f, 0.0f }, sub_0000000140236A90(pUnit));

    for (const entt::entity *p = tObject.pObject->pEntities, *pEnd = p + tObject.pObject->nEntities; p != pEnd; ++p)
    {
        const entt::entity nEntity = *p;
        Storage<Physics_1404F5350>& tPhysics = ((Registry_140521BE0*)pRegistry)->Assure();
        Physics_1404F5350* pPhysics;
        if (tPhysics.contains(nEntity) && (pPhysics = &tPhysics.get(nEntity)) != nullptr)
        {
            const __m128 vXY = _mm_castpd_ps(_mm_load_sd((const double*)&tPlace.x));
            Guard_1404F5350 tGuard(&sub_00000001405A66C0()->tLock);
            alignas(16) TransformF_1404F5350 tTransform;
            _mm_store_ps(&tTransform.x, _mm_movelh_ps(vXY, _mm_load_ss(&tPlace.z)));
            _mm_store_ps(&tTransform.qx, _mm_loadu_ps(&tRotation.x));
            sub_00000001406F1F50(pPhysics->nHandle, (const Transform_1406F1F50*)&tTransform);
        }
        if (Mesh_1404F5350* pMesh = TryGet<Mesh_1404F5350>(((Registry_140525150*)pRegistry)->Assure(), nEntity))
            (*pMesh->ppGraphics)->bMoved = true;
    }
    if (Root_1404F5350* pRoot = TryGet<Root_1404F5350>(((Registry_140523940*)pRegistry)->sub_0000000140520BD0(), tObject.pObject->nRoot))
        pRoot->bMoved = true;
    if (pUnit->nType == 0)
        ((bool*)sub_00000001407EA880())[0x1267F8] = true;

    View_1404F5350 tView{ ((Registry_1404DA110*)pRegistry)->Assure(), ((Registry_140522F10*)pRegistry)->Assure() };
    const Visit_140525360 tVisit{ pRegistry, pUnit, tPlace };
    tView.sub_0000000140525360(tVisit);
}
