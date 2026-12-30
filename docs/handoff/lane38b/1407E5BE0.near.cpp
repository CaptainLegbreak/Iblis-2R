#include <xmmintrin.h>

struct Matrix_1406F26B0
{
    __m128 vRow0;
    __m128 vRow1;
    __m128 vRow2;
    __m128 vRow3;
};
struct Vec3
{
    float x;
    float y;
    float z;
};
extern const Matrix_1406F26B0 g_00000001415C3590;   // 0x00000001415C3590
extern const Vec3 g_0000000141579EB0;   // 0x0000000141579EB0

struct Pair
{
    int n0;
    int n4;
};
struct Camera_1407E5BE0
{
    Matrix_1406F26B0 t000;                  // 0x000
    Matrix_1406F26B0 t040;                  // 0x040
    Matrix_1406F26B0 t080;                  // 0x080
    Matrix_1406F26B0 t0C0;                  // 0x0C0
    Matrix_1406F26B0 t100;                  // 0x100
    int nCascades;                          // 0x140
    float fNear;                            // 0x144
    float fFar;                             // 0x148
    float fWidth;                           // 0x14C
    float fHeight;                          // 0x150
    float f154;                             // 0x154
    float f158;                             // 0x158
    float f15C;                             // 0x15C
    float f160;                             // 0x160
    Vec3 v164;                              // 0x164
    int n170;                               // 0x170
    int n174;                               // 0x174
    char pad178[8];
    Matrix_1406F26B0 tBias;                 // 0x180
    int n1C0;                               // 0x1C0
    int n1C4;                               // 0x1C4
    int n1C8;                               // 0x1C8
    char pad1CC[0x210 - 0x1CC];
    Matrix_1406F26B0 t210;                  // 0x210
    char pad250[0x18];
    bool b268;                              // 0x268

    Camera_1407E5BE0();
};

// Sets a shadow camera to its defaults: identity matrices, a range of 50 to 300 and the matrix that takes clip space to texture space.
// 0x00000001407E5BE0
Camera_1407E5BE0::Camera_1407E5BE0()
    : t000(g_00000001415C3590), t040(g_00000001415C3590), t080(g_00000001415C3590), t0C0(g_00000001415C3590), t100(g_00000001415C3590)
    , tBias{ _mm_set_ps(0.0f, 0.0f, 0.0f, 0.5f), _mm_set_ps(0.0f, 0.0f, -0.5f, 0.0f), _mm_set_ps(0.0f, 1.0f, 0.0f, 0.0f), _mm_set_ps(1.0f, 0.0f, 0.5f, 0.5f) }
{
    nCascades = 3; fNear = 50.0f; fFar = 300.0f; fWidth = 200.0f; fHeight = 200.0f; f154 = 1.5f; f158 = 0.0f; f15C = 0.0f; f160 = 0.0f;
    n170 = 1; n174 = 0;
    v164 = g_0000000141579EB0;
    n1C0 = 0; n1C4 = 1; n1C8 = 0;
    t210 = Matrix_1406F26B0();
    b268 = false;
}
 