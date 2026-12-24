// iblis: std:c++17
#include <intrin.h>
#include <cstdint>
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct Vec3_140867150 { float x, y, z; };
struct Camera_140867150
{
    Vec3_140867150 GroundPoint() const;   // 0x0000000140867150
};
struct Instance_14152C930;
Instance_14152C930* sub_00000001407EA880();   // 0x00000001407EA880
struct Camera_14058B180;
Camera_14058B180* sub_0000000140801D40();   // 0x0000000140801D40
struct World_14066B4D0
{
    char a00[0x70];
    entt::registry* pRegistry;                 // 0x70
};
void* sub_000000014066B4D0();   // 0x000000014066B4D0

struct Vec4_14058C850
{
    float x, y, z, w;
    Vec4_14058C850(const Vec3_140867150& v, float d) { x = v.x; y = v.y; z = v.z; w = d; } 
};
struct Matrix_140B51B50 { __m128 r[4]; };
// The matrix of a position, a rotation and a scale.
Matrix_140B51B50 sub_0000000140B51B50(const Vec4_14058C850& vPosition, const __m128& qRotation, const __m128& vScale);   // 0x0000000140B51B50

struct Attachment_14058C850
{
    Matrix_140B51B50 tLocal;                   // 0x00
    Matrix_140B51B50 tWorld;                   // 0x40
    Matrix_140B51B50 tPrevious;                // 0x80
    entt::entity nParent;                      // 0xC0
    char aC4[0xC];

    void SetLocal(const Matrix_140B51B50& t)
    {
        tLocal = t;
        if (nParent == entt::null)
        {
            tPrevious = tWorld;
            tWorld = t;
        }
    }
};
template<> template<> entt::storage_traits<entt::entity, Attachment_14058C850>::storage_type* entt::registry::assure<Attachment_14058C850>();   // 0x0000000140175400

struct Owner_14058C850
{
    char a00[0x64];
    entt::entity nEntity;                      // 0x64

    void sub_000000014058C850();
};

inline Matrix_140B51B50 Compose(Vec4_14058C850 vPosition, const __m128& qRotation, const __m128& vScale) { return sub_0000000140B51B50(vPosition, qRotation, vScale); }

inline Matrix_140B51B50 MakeMatrix(const Vec3_140867150& p) { const __m128 s = _mm_set1_ps(1.0f); return Compose(Vec4_14058C850(p, 0.0f), _mm_setr_ps(0.0f, 0.0f, 0.0f, 1.0f), s); }

// Puts the entity at the point of the ground that the camera looks at.
// 0x000000014058C850
void Owner_14058C850::sub_000000014058C850()
{
    sub_00000001407EA880();
    const Camera_140867150* const pCamera = reinterpret_cast<Camera_140867150*>(sub_0000000140801D40());
    World_14066B4D0* const pWorld = static_cast<World_14066B4D0*>(sub_000000014066B4D0());
    if (!pCamera)
        return;
    entt::registry& tRegistry = *pWorld->pRegistry;
    const entt::entity& n = nEntity;
    if (!tRegistry.valid(n))
        return;
    Attachment_14058C850& t = tRegistry.get<Attachment_14058C850>(n);
    t.SetLocal(MakeMatrix(pCamera->GroundPoint()));
}
