#include <intrin.h>
extern "C" float roundf(float);
struct Point{int x,y;};struct Result{int v[3];};
struct Owner_140926140{Result Compute(const Point&,const float&);};
inline float ToFloat(int value){return _mm_cvtss_f32(_mm_cvtepi32_ps(_mm_cvtsi32_si128(value)));}
// Non-original meaningful three-component result and SIMD integer point conversions, physical member sret inRDX.
// 0x0000000140926140
Result Owner_140926140::Compute(const Point&point,const float&scale){int x=static_cast<int>(static_cast<long long>(roundf(ToFloat(point.x)*scale)))>>1;int y=static_cast<int>(static_cast<long long>(roundf(ToFloat(point.y)*scale)))>>1;Result result{{x>1?x:1,y>1?y:1,1}};return result;}

