// iblis: std:c++17
#include <emmintrin.h>
// non-original explicit SSE scalar math models the observed hardware-only SQRTSS/ANDPS, without CRT errno fallback branches.
inline float Root(float value){return _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(value)));}
inline float Absolute(float value){return _mm_cvtss_f32(_mm_and_ps(_mm_set_ss(value),_mm_castsi128_ps(_mm_set1_epi32(0x7fffffff))));}
#include <cfloat>
struct Point {float x,y;};
// 0x000000014028C0B0
bool sub_000000014028C0B0(Point p,Point a,Point b){float pax=p.x-a.x,pay=p.y-a.y;float pbx=b.x-p.x,pby=b.y-p.y;float abx=b.x-a.x,aby=b.y-a.y;float pa=pax*pax+pay*pay,pb=pbx*pbx+pby*pby,ab=abx*abx+aby*aby;return Absolute(Root(pb)+Root(pa)-Root(ab))<=FLT_EPSILON;}


