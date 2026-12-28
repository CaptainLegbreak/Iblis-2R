#include <emmintrin.h>
// Draws a frame of the cursor's sprite at a point, moved up and to the left by half the cursor's size.
struct Point_1400A4CF0
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
};
struct Texture_1400A4CF0
{
    int a00[4] = {};
    void* p10 = nullptr;
    void* p18 = nullptr;
};
struct DrawOptions_1400A4CF0
{
    __m128 tColor = _mm_setr_ps(1.0f, 1.0f, 1.0f, 0.0f);   // 0x00
    float fAlpha = 1.0f;                    // 0x10
    int n14 = 0;                            // 0x14
    int nFrame = 0;                         // 0x18
    bool b1C = false;                       // 0x1C
    bool b1D = false;                       // 0x1D
    bool b1E = false;                       // 0x1E
    __m128i t20 = _mm_setzero_si128();      // 0x20
    __m128 t30 = _mm_setzero_ps();          // 0x30
    __m128 t40 = _mm_setzero_ps();          // 0x40
    void* p50 = nullptr;                    // 0x50
    bool b58 = false;                       // 0x58
    int n5C = 0;                            // 0x5C
    Texture_1400A4CF0 t60;                 // 0x60
    __m128 t80 = _mm_setzero_ps();          // 0x80
    __m128 t90 = _mm_setzero_ps();          // 0x90
    int nA0 = 0;                            // 0xA0
};
struct Sprite_1400A4CF0;
extern Sprite_1400A4CF0 g_0000000141D22910;   // 0x0000000141D22910
extern int g_0000000141DE1170;   // 0x0000000141DE1170
extern int g_0000000141DE1174;   // 0x0000000141DE1174
void sub_00000001405F4080(Sprite_1400A4CF0* pSprite, const Point_1400A4CF0* pPosition, const DrawOptions_1400A4CF0* pOptions, float fScale);   // 0x00000001405F4080

inline Point_1400A4CF0 operator-(const Point_1400A4CF0& a, const Point_1400A4CF0& b) { Point_1400A4CF0 t = { a.nX - b.nX, a.nY - b.nY }; return t; }
inline Point_1400A4CF0 Moved(Point_1400A4CF0 t, int nWidth, int nHeight, float fScale) { t.nX -= (int)((float)(nWidth / 2) * fScale); t.nY -= (int)((float)(nHeight / 2) * fScale); return t; }
// 0x00000001400A4CF0
void sub_00000001400A4CF0(Point_1400A4CF0 tPosition, int nFrame, float fScale)
{
    if (nFrame == -1)
        return;
    const Point_1400A4CF0 tDraw = { tPosition.nX - (int)((float)(g_0000000141DE1170 / 2) * fScale), tPosition.nY - (int)((float)(g_0000000141DE1174 / 2) * fScale) };
    DrawOptions_1400A4CF0 tOptions;
    tOptions.nFrame = nFrame;
    sub_00000001405F4080(&g_0000000141D22910, &tDraw, &tOptions, fScale);
}
