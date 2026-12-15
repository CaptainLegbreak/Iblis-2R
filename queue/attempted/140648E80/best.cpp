typedef union __declspec(intrin_type) __declspec(align(16)) __m128 { float m128_f32[4]; } __m128;
struct Float4_140648E80 { float x, y, z, w; };
struct alignas(16) Float4A_140648E80 { float x, y, z, w; };
struct Matrix_140648E80 { Float4A_140648E80 tRow0, tRow1, tRow2, tRow3; };
struct Camera_140648E80 { char _unk0x00[0x11C]; Float4_140648E80 tRotation; };
void sub_000000014085BA30();   // 0x000000014085BA30
Camera_140648E80* sub_0000000140872F80();   // 0x0000000140872F80
Matrix_140648E80 sub_0000000140BCBEF0(Float4A_140648E80 tPosition, Float4A_140648E80 tRotation, Float4A_140648E80 tScale);   // 0x0000000140BCBEF0
extern const __m128 g_0000000141825180;   // 0x0000000141825180
struct Scope_140648E80 { Scope_140648E80() { sub_000000014085BA30(); } ~Scope_140648E80() { sub_000000014085BA30(); } };

// Builds a transform from pPosition (w cleared), the camera rotation and the unit scale; the result is unused.
// 0x0000000140648E80
void sub_0000000140648E80(void* pUnused, const Float4_140648E80* pPosition)
{
    Float4_140648E80 tPos = *pPosition;
    Scope_140648E80 tScope;
    Float4A_140648E80 tRotation = *(const Float4A_140648E80*)&sub_0000000140872F80()->tRotation;
    Float4A_140648E80 tPosition = { tPos.x, tPos.y, tPos.z, 0.0f };
    Matrix_140648E80 tMatrix = sub_0000000140BCBEF0(tPosition, tRotation, *(const Float4A_140648E80*)&g_0000000141825180);
}
