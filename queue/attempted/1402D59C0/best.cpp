#include <cmath>
#include <cfloat>
#include <emmintrin.h>
struct FloatPoint{float x,y;};struct PackedPoint{unsigned short x,y;};
namespace Geometry{static __declspec(noinline) bool sub_00000001402D58F0(FloatPoint,FloatPoint,FloatPoint);}
// Full direct-callee triangle distance test reconstructed from guarded58F0 body and read epsilon FLT_EPSILON; private linkage models actual clobbers, no invented preservation.
// 0x00000001402D58F0
bool Geometry::sub_00000001402D58F0(FloatPoint a,FloatPoint b,FloatPoint c){auto Sqrt=[](float value){return _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(value)));};float abY=a.y-b.y,abX=a.x-b.x;float acY=c.y-a.y,acX=c.x-a.x;float bcX=c.x-b.x,bcY=c.y-b.y;float error=(Sqrt(abY*abY+abX*abX)+Sqrt(acY*acY+acX*acX))-Sqrt(bcY*bcY+bcX*bcX);return _mm_cvtss_f32(_mm_and_ps(_mm_set_ss(error),_mm_castsi128_ps(_mm_set1_epi32(0x7fffffff))))<=FLT_EPSILON;}
// Non-original integer-vector conversion view preserves observed CVTDQ2PS packed scalar conversion (not scalar CVTSI2SS).
inline float Convert(unsigned value){return _mm_cvtss_f32(_mm_cvtepi32_ps(_mm_cvtsi32_si128(value)))+0.5f;}
// 0x00000001402D59C0
bool sub_00000001402D59C0(PackedPoint a,PackedPoint b,PackedPoint* points,int count){if(count<1)return false;FloatPoint start{Convert(a.x),Convert(a.y)},previous{Convert(b.x),Convert(b.y)};bool found=false;for(long long i=0;i<count;++i){FloatPoint current{Convert(points[i].x),Convert(points[i].y)};if(Geometry::sub_00000001402D58F0(start,previous,current)){found=true;break;}previous=current;}return found;}
