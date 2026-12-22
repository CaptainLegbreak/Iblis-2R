#include <xmmintrin.h>

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Registry_1401B2D50;
struct Registry_1408342B0;
struct Registry_140828A30;
enum class Entity : unsigned int {};

struct Vec4_140644A30
{
    __m128 v;
};

// The entity's world transform: rows 0 to 2 are the axes and row 3 the position.
struct Component_14054CA70
{
    char unk0x00[0x40];
    Vec4_140644A30 aRows[4];                // 0x40
    char unk0x80[0x50];
};

struct Vector_140829420
{
    __m128 v;
    __forceinline Vector_140829420(__m128 x) : v(x) {}
};
struct Transform_140761C50
{
    Vector_140829420 vPosition;             // 0x00
    Vector_140829420 vRotation;             // 0x10
    __forceinline Transform_140761C50(__m128 p, __m128 r) : vPosition(p), vRotation(r) {}
};

struct Physics_1406156B0
{
    char unk0x000[0x138];
    _RTL_SRWLOCK tLock;                     // 0x138
};

struct Body_140574A50
{
    unsigned long long nHandle;             // 0x00
};

struct Shape_140829420
{
    char unk0x00[0xC8];
    char nKind;                             // 0xC8
};

struct Part_140829420
{
    char unk0x00[0x50];
    Shape_140829420* pShape;                // 0x50
    char unk0x58[0x02];
    short nType;                            // 0x5A
};

struct Model_140829420
{
    char unk0x00[0x50];
    Part_140829420** pParts;                // 0x50
    unsigned long long nParts;              // 0x58
};

struct Registry_140829420;
Body_140574A50* sub_0000000140574A50(Registry_140829420* pRegistry);   // 0x0000000140574A50
void sub_0000000140627CC0(Model_140829420* pModel, Body_140574A50* pBody, unsigned int nEntity);   // 0x0000000140627CC0
void sub_00000001408333C0(Registry_1408342B0* pRegistry, unsigned int nEntity);   // 0x00000001408333C0
Component_14054CA70* sub_000000014054CA70(Registry_1401B2D50* pRegistry, Entity nEntity);   // 0x000000014054CA70
__m128 sub_0000000140BCBD60(const Vec4_140644A30* pSource);   // 0x0000000140BCBD60
Physics_1406156B0* sub_00000001406156B0();   // 0x00000001406156B0
int sub_0000000140761C50(unsigned long long nHandle, const Transform_140761C50* pTransform);   // 0x0000000140761C50
char sub_0000000140761BE0(unsigned long long nHandle);   // 0x0000000140761BE0
void sub_000000014055C6D0(Registry_140828A30* pRegistry, unsigned int nEntity);   // 0x000000014055C6D0

extern const __m128 g_000000014165B8F0;   // 0x000000014165B8F0

// Builds the entity's physics body from the model, unless a part of kind 5 has a shape that isn't kind 4, and places
// the body at the entity's transform.
// 0x0000000140829420
bool sub_0000000140829420(Registry_140829420* pRegistry, unsigned int nEntity, Model_140829420* pModel)
{
    for (Part_140829420** pp = pModel->pParts; pp != pModel->pParts + pModel->nParts; ++pp)
    {
        Part_140829420* pPart = *pp;
        if (pPart->nType == 5 && pPart->pShape && pPart->pShape->nKind != 4)
            return false;
    }
    Body_140574A50* pBody = sub_0000000140574A50(pRegistry);
    sub_0000000140627CC0(pModel, pBody, nEntity);
    sub_00000001408333C0((Registry_1408342B0*)pRegistry, nEntity);
    Component_14054CA70* pComponent = sub_000000014054CA70((Registry_1401B2D50*)pRegistry, (Entity)nEntity);
    if (pComponent)
    {
        const Vec4_140644A30* m = pComponent->aRows;
        __m128 v = g_000000014165B8F0;
        __m128 vPosition = _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(v, v, 0xAA), m[2].v),
            _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(v, v, 0x00), m[0].v), m[3].v), _mm_mul_ps(_mm_shuffle_ps(v, v, 0x55), m[1].v)));
        __m128 vRotation = sub_0000000140BCBD60(m);
        Physics_1406156B0* pPhysics = sub_00000001406156B0();
        AcquireSRWLockExclusive(&pPhysics->tLock);
        Transform_140761C50 tTransform(vPosition, vRotation);
        sub_0000000140761C50(pBody->nHandle, &tTransform);
        ReleaseSRWLockExclusive(&pPhysics->tLock);
        if (!sub_0000000140761BE0(pBody->nHandle) || sub_0000000140761BE0(pBody->nHandle) == 1)
            sub_000000014055C6D0((Registry_140828A30*)pRegistry, nEntity);
    }
    return true;
}
