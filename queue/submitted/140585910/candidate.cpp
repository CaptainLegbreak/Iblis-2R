#include <intrin.h>

extern "C" float sinf(float fValue);   // 0x00000001414FDE70
extern "C" float cosf(float fValue);   // 0x00000001414FD970

struct Vec3_140585910 { float x, y, z; };
inline Vec3_140585910 operator*(const Vec3_140585910& v, float f) { return { v.x * f, v.y * f, v.z * f }; }

struct SinCos_140585910
{
    float fSin;
    float fCos;

    explicit SinCos_140585910(float f) : fSin(sinf(f)), fCos(cosf(f)) {}
};
struct Vec4_140585910
{
    float x, y, z, w;

    Vec4_140585910(float a, float b, float c, float d) : x(a), y(b), z(c), w(d) {}
    Vec4_140585910(const Vec3_140585910& v, float d) { x = v.x; y = v.y; z = v.z; w = d; }

    static Vec4_140585910 FromAxisAngle(const Vec3_140585910& vAxis, float fAngle)
    {
        const SinCos_140585910 t(fAngle * 0.5f);
        return Vec4_140585910(vAxis * t.fSin, t.fCos);
    }
};
struct Matrix_140B51B50 { __m128 r[4]; };
// The matrix of a position, a rotation and a scale.
Matrix_140B51B50 sub_0000000140B51B50(const Vec4_140585910& vPosition, const Vec4_140585910& qRotation, const Vec4_140585910& vScale);   // 0x0000000140B51B50
inline Matrix_140B51B50 Compose(Vec4_140585910 vPosition, Vec4_140585910 qRotation, const Vec4_140585910& vScale) { return sub_0000000140B51B50(vPosition, qRotation, vScale); }

struct Component_1404DE1F0
{
    Matrix_140B51B50 tLocal;                   // 0x00
    Matrix_140B51B50 tWorld;                   // 0x40
    Matrix_140B51B50 tPrevious;                // 0x80
    unsigned int nParent;                      // 0xC0

    void SetLocal(const Matrix_140B51B50& t)
    {
        tLocal = t;
        if ((nParent & 0xFFFFF) == 0xFFFFF)
        {
            tPrevious = tWorld;
            tWorld = t;
        }
    }
};
void* sub_000000014066B4D0();   // 0x000000014066B4D0
struct Registry_140175400;
Component_1404DE1F0* sub_00000001404DE1F0(Registry_140175400* pRegistry, unsigned int nEntity);   // 0x00000001404DE1F0
// iblis: differs an entity is a plain number here; its definition uses the entity type of EnTT

struct EntityList_1405864F0
{
    char a00[0xA8];
    unsigned int nEntity;                      // 0xA8
};
struct Group_1405864F0
{
    EntityList_1405864F0* pList;               // 0x00
    char pad08[0x1E8 - 0x08];
};
extern Group_1405864F0 g_0000000141D2F808[];   // 0x0000000141D2F808

// Puts the group's main entity at a place, turned by an angle in degrees about the vertical axis, and scales it.
// 0x0000000140585910
void sub_0000000140585910(int nGroup, const Vec3_140585910& vPosition, float fAngle, float fScale)
{
    if ((unsigned int)nGroup > 64)
        return;
    const EntityList_1405864F0* const pList = g_0000000141D2F808[nGroup].pList;
    if (!pList)
        return;
    const unsigned int nEntity = pList->nEntity;
    void* const pRegistry = sub_000000014066B4D0();
    Component_1404DE1F0* const pTransform = sub_00000001404DE1F0(static_cast<Registry_140175400*>(pRegistry), nEntity);
    if (!pTransform)
        return;
    const Vec4_140585910 q = Vec4_140585910::FromAxisAngle({ 0.0f, 1.0f, 0.0f }, fAngle * 3.14159265f / 180.0f);
    const Vec4_140585910 p(vPosition, 0.0f);
    const Vec4_140585910 s(fScale, fScale, fScale, 1.0f);
    pTransform->SetLocal(Compose(p, q, s));
}
