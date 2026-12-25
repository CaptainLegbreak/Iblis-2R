#include <xmmintrin.h>

struct Matrix_140B51B50
{
    __m128 r[4];

    Matrix_140B51B50() {}

};
// The matrix of a position, a rotation and a scale.
Matrix_140B51B50 sub_0000000140B51B50(const __m128& vPosition, const __m128& qRotation, const __m128& vScale);   // 0x0000000140B51B50

struct Quat_1405D94D0
{
    float x, y, z, w;

    Quat_1405D94D0(const Quat_1405D94D0& t) : x(t.x), y(t.y), z(t.z), w(t.w) {}
};
union Vector_1405D94D0
{
    __m128 v;
    struct { float x, y, z, w; };

    Vector_1405D94D0(__m128 t) : v(t) {}
    Vector_1405D94D0(float a, float b, float c, float d) { x = a; y = b; z = c; w = d; }
    Vector_1405D94D0(const Quat_1405D94D0& t) { x = t.x; y = t.y; z = t.z; w = t.w; }
    Vector_1405D94D0(const Vector_1405D94D0& t) { v = t.v; }
};
inline Matrix_140B51B50 Compose(Vector_1405D94D0 vPosition, Vector_1405D94D0 qRotation, Vector_1405D94D0 vScale) { return sub_0000000140B51B50(vPosition.v, qRotation.v, vScale.v); }

struct Instance_14152C930;
Instance_14152C930* sub_00000001407EA880();   // 0x00000001407EA880
struct Camera_14058B180
{
    char a000[0x11C];
    Quat_1405D94D0 qRotation;                  // 0x11C

    Vector_1405D94D0 GetRotation() const { return Vector_1405D94D0(qRotation); }
};
Camera_14058B180* sub_0000000140801D40();   // 0x0000000140801D40

// Works out the matrix of a point turned as the camera is; nothing uses it.
// No stack cookie in the image: the link saw that 0x140B51B50 only writes its result.
// 0x00000001405D94D0
__declspec(safebuffers) void sub_00000001405D94D0(void* pUnused, const Vector_1405D94D0& vPoint)
{
    const Vector_1405D94D0 v = vPoint;
    sub_00000001407EA880();
    const Camera_14058B180* const pCamera = sub_0000000140801D40();
    const Vector_1405D94D0 q(pCamera->GetRotation().v);
    const Matrix_140B51B50 m = Compose(Vector_1405D94D0(v.x, v.y, v.z, 0.0f), q, _mm_set1_ps(1.0f));
    sub_00000001407EA880();
}
