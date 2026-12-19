#include <xmmintrin.h>
#include <math.h>

float PATH_WrapDirectionValue(float,float,float); // 0x000000014026A2F0
struct PointU_14028BD30 {unsigned x,y;};
struct PointI_14028BD30 {int x,y;};
inline float Difference_14028BD30(unsigned a,unsigned b){if(a>b)return (float)(a-b)*-1.0f;return (float)(b-a);}
// non-original: inferred const-reference clamp and two-float value interfaces express the observed math dataflow; canonical original math types are unidentified.
inline const float& Clamp_14028BD30(const float& value,const float& low,const float& high){return value<low?low:(value>high?high:value);}
struct VectorF_14028BD30 {float x,y;VectorF_14028BD30(float a,float b):x(a),y(b){}VectorF_14028BD30 operator*(float scale)const{return VectorF_14028BD30(x*scale,y*scale);}};
// Produces a normalized fixed-point step and a wrapped64-direction index between packed coordinates.
// 0x000000014028BD30
void sub_000000014028BD30(PointU_14028BD30 from,PointU_14028BD30 to,PointI_14028BD30* step,unsigned* direction){float dx=Difference_14028BD30(from.x,to.x),dy=Difference_14028BD30(from.y,to.y);dx*=1.52587890625e-05f;dy*=1.52587890625e-05f;float lengthSquared=dx*dx+dy*dy;if(lengthSquared>1.1754943508222875e-35f){VectorF_14028BD30 normalized=VectorF_14028BD30(dx,dy)*(1.0f/_mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(lengthSquared))));dx=normalized.x;dy=normalized.y;step->x=(int)(dx*4096.0f);step->y=(int)(dy*4096.0f);}else{step->x=0;step->y=0;}const float upper=64.0f;float angle=-atan2f(dx,dy)-2.356194496154785f;angle=PATH_WrapDirectionValue(angle,-3.1415927410125732f,3.1415927410125732f);float scaled=(angle-(-3.1415927410125732f))*10.18591594696045f+0.0f;float bounded=Clamp_14028BD30(scaled,0.0f,upper);*direction=((int)roundf(bounded))&63;}
