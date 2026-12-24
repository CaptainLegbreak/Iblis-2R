#include <xmmintrin.h>

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Registry_140175400;
struct Registry_1407C3170;
struct Registry_1407B78F0;
enum class Entity : unsigned int {};

struct Vec4_1405D50C0
{
    __m128 v;
};

// The entity's world transform: rows 0 to 2 are the axes and row 3 the position.
struct Component_1404DE1F0
{
    char unk0x00[0x40];
    Vec4_1405D50C0 aRows[4];                // 0x40
    char unk0x80[0x50];
};

struct Vector_1407B82E0
{
    __m128 v;
    __forceinline Vector_1407B82E0(__m128 x) : v(x) {}
};
struct Transform_1406F1F50
{
    Vector_1407B82E0 vPosition;             // 0x00
    Vector_1407B82E0 vRotation;             // 0x10
    __forceinline Transform_1406F1F50(__m128 p, __m128 r) : vPosition(p), vRotation(r) {}
};

struct Physics_1405A66C0
{
    char unk0x000[0x138];
    _RTL_SRWLOCK tLock;                     // 0x138
};

struct Body_140506040
{
    unsigned long long nHandle;             // 0x00
};

struct Shape_1407B82E0
{
    char unk0x00[0xC8];
    char nKind;                             // 0xC8
};

struct Part_1407B82E0
{
    char unk0x00[0x50];
    Shape_1407B82E0* pShape;                // 0x50
    char unk0x58[0x02];
    short nType;                            // 0x5A
};

struct Model_1407B82E0
{
    char unk0x00[0x50];
    Part_1407B82E0** pParts;                // 0x50
    unsigned long long nParts;              // 0x58
};

struct Registry_1407B82E0;
Body_140506040* sub_0000000140506040(Registry_1407B82E0* pRegistry);   // 0x0000000140506040
void sub_00000001405B8370(Model_1407B82E0* pModel, Body_140506040* pBody, unsigned int nEntity);   // 0x00000001405B8370
void sub_00000001407C2280(Registry_1407C3170* pRegistry, unsigned int nEntity);   // 0x00000001407C2280
Component_1404DE1F0* sub_00000001404DE1F0(Registry_140175400* pRegistry, Entity nEntity);   // 0x00000001404DE1F0
__m128 sub_0000000140B519C0(const Vec4_1405D50C0* pSource);   // 0x0000000140B519C0
Physics_1405A66C0* sub_00000001405A66C0();   // 0x00000001405A66C0
int sub_00000001406F1F50(unsigned long long nHandle, const Transform_1406F1F50* pTransform);   // 0x00000001406F1F50
char sub_00000001406F1EE0(unsigned long long nHandle);   // 0x00000001406F1EE0
void sub_00000001404EDD80(Registry_1407B78F0* pRegistry, unsigned int nEntity);   // 0x00000001404EDD80

extern const __m128 g_0000000141579B60;   // 0x0000000141579B60

// Builds the entity's physics body from the model, unless a part of kind 5 has a shape that isn't kind 4, and places
// the body at the entity's transform.
// 0x00000001407B82E0
bool sub_00000001407B82E0(Registry_1407B82E0* pRegistry, unsigned int nEntity, Model_1407B82E0* pModel)
{
    for (Part_1407B82E0** pp = pModel->pParts; pp != pModel->pParts + pModel->nParts; ++pp)
    {
        Part_1407B82E0* pPart = *pp;
        if (pPart->nType == 5 && pPart->pShape && pPart->pShape->nKind != 4)
            return false;
    }
    Body_140506040* pBody = sub_0000000140506040(pRegistry);
    sub_00000001405B8370(pModel, pBody, nEntity);
    sub_00000001407C2280((Registry_1407C3170*)pRegistry, nEntity);
    Component_1404DE1F0* pComponent = sub_00000001404DE1F0((Registry_140175400*)pRegistry, (Entity)nEntity);
    if (pComponent)
    {
        const Vec4_1405D50C0* m = pComponent->aRows;
        __m128 v = g_0000000141579B60;
        __m128 vPosition = _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(v, v, 0xAA), m[2].v),
            _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(v, v, 0x00), m[0].v), m[3].v), _mm_mul_ps(_mm_shuffle_ps(v, v, 0x55), m[1].v)));
        __m128 vRotation = sub_0000000140B519C0(m);
        Physics_1405A66C0* pPhysics = sub_00000001405A66C0();
        AcquireSRWLockExclusive(&pPhysics->tLock);
        Transform_1406F1F50 tTransform(vPosition, vRotation);
        sub_00000001406F1F50(pBody->nHandle, &tTransform);
        ReleaseSRWLockExclusive(&pPhysics->tLock);
        if (!sub_00000001406F1EE0(pBody->nHandle) || sub_00000001406F1EE0(pBody->nHandle) == 1)
            sub_00000001404EDD80((Registry_1407B78F0*)pRegistry, nEntity);
    }
    return true;
}
