typedef union __declspec(intrin_type) __declspec(align(16)) __m128 { float m128_f32[4]; } __m128;
struct Float4_1405D94D0 { float x, y, z, w; };
struct alignas(16) Float4A_1405D94D0 { float x, y, z, w; };
struct Matrix_1405D94D0 { Float4A_1405D94D0 tRow0, tRow1, tRow2, tRow3; };
struct Camera_1405D94D0 { char _unk0x00[0x11C]; Float4_1405D94D0 tRotation; };
void sub_00000001407EA880();   // 0x00000001407EA880
Camera_1405D94D0* sub_0000000140801D40();   // 0x0000000140801D40
Matrix_1405D94D0 sub_0000000140B51B50(Float4A_1405D94D0 tPosition, Float4A_1405D94D0 tRotation, Float4A_1405D94D0 tScale);   // 0x0000000140B51B50
extern const __m128 g_00000001417384C0;   // 0x00000001417384C0
struct Scope_1405D94D0 { Scope_1405D94D0() { sub_00000001407EA880(); } ~Scope_1405D94D0() { sub_00000001407EA880(); } };

// Builds a transform from pPosition (w cleared), the camera rotation and the unit scale; the result is unused.
// 0x00000001405D94D0
void sub_00000001405D94D0(void* pUnused, const Float4_1405D94D0* pPosition)
{
    Float4_1405D94D0 tPos = *pPosition;
    Scope_1405D94D0 tScope;
    Float4A_1405D94D0 tRotation = *(const Float4A_1405D94D0*)&sub_0000000140801D40()->tRotation;
    Float4A_1405D94D0 tPosition = { tPos.x, tPos.y, tPos.z, 0.0f };
    Matrix_1405D94D0 tMatrix = sub_0000000140B51B50(tPosition, tRotation, *(const Float4A_1405D94D0*)&g_00000001417384C0);
}
