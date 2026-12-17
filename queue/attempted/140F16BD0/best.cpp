#include <xmmintrin.h>
extern const __m128 cPhase; // 0x00000001416CED70
extern const __m128 cMask; // 0x00000001416CEA60
extern const __m128 cScale; // 0x0000000141D26B10
extern const __m128 cOffset; // 0x00000001416CED80
extern const __m128 cCorrection; // 0x00000001416CEDF0
extern const __m128 cQuarter; // 0x00000001416CEB30
extern const __m128 cLimit; // 0x00000001416CEAA0
extern const __m128 cWrap; // 0x00000001416CEAD0
inline __m128 Approx_140F16BD0(__m128 x){__m128 y=_mm_mul_ps(_mm_add_ps(_mm_mul_ps(_mm_and_ps(x,cMask),cScale),cOffset),x);return _mm_add_ps(_mm_mul_ps(_mm_sub_ps(_mm_mul_ps(_mm_and_ps(y,cMask),y),y),cCorrection),y);}
// 0x0000000140F16BD0
void sub_0000000140F16BD0(const float* pIn,float* pFirst,float* pSecond){_mm_storeu_ps(pFirst,Approx_140F16BD0(_mm_add_ps(_mm_loadu_ps(pIn),cPhase)));__m128 x=_mm_sub_ps(_mm_loadu_ps(pIn),cQuarter);x=_mm_sub_ps(x,_mm_and_ps(_mm_cmpnle_ps(x,cLimit),cWrap));_mm_storeu_ps(pSecond,Approx_140F16BD0(x));}
