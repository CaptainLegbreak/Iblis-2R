#include <xmmintrin.h>
#include <math.h>

float PATH_WrapDirectionValue(float,float,float); // 0x0000000140223470
struct PointU_140244D00 {unsigned x,y;};
struct PointI_140244D00 {int x,y;};
inline float Difference_140244D00(unsigned a,unsigned b){if(a>b)return (float)(a-b)*-1.0f;return (float)(b-a);}
// non-original: inferred const-reference clamp and two-float value interfaces express the observed math dataflow; canonical original math types are unidentified.
inline const float& Clamp_140244D00(const float& value,const float& low,const float& high){return value<low?low:(value>high?high:value);}
struct VectorF_140244D00 {float x,y;VectorF_140244D00(float a,float b):x(a),y(b){}VectorF_140244D00 operator*(float scale)const{return VectorF_140244D00(x*scale,y*scale);}};
// Produces a normalized fixed-point step and a wrapped64-direction index between packed coordinates.
// 0x0000000140244D00
void sub_0000000140244D00(PointU_140244D00 from,PointU_140244D00 to,PointI_140244D00* step,unsigned* direction){float dx=Difference_140244D00(from.x,to.x),dy=Difference_140244D00(from.y,to.y);dx*=1.52587890625e-05f;dy*=1.52587890625e-05f;float lengthSquared=dx*dx+dy*dy;if(lengthSquared>1.1754943508222875e-35f){VectorF_140244D00 normalized=VectorF_140244D00(dx,dy)*(1.0f/_mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(lengthSquared))));dx=normalized.x;dy=normalized.y;step->x=(int)(dx*4096.0f);step->y=(int)(dy*4096.0f);}else{step->x=0;step->y=0;}const float upper=64.0f;float angle=-atan2f(dx,dy)-2.356194496154785f;angle=PATH_WrapDirectionValue(angle,-3.1415927410125732f,3.1415927410125732f);float scaled=(angle-(-3.1415927410125732f))*10.18591594696045f+0.0f;float bounded=Clamp_140244D00(scaled,0.0f,upper);*direction=((int)roundf(bounded))&63;}
