#include <emmintrin.h>
// non-original explicit SSE scalar math models the observed hardware-only SQRTSS/ANDPS, without CRT errno fallback branches.
inline float Root(float value){return _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(value)));}
struct Point {float x,y;};
struct Object {char pad[0x22c];Point direction;float time;unsigned long long history;};
extern unsigned long long g_0000000141EFA878; // 0x0000000141EFA878
inline Point Normalize(const Point& p){float squared=p.x*p.x+p.y*p.y;if(squared>1.1754943508222875e-35f){float inverse=1.0f/Root(squared);return Point{p.x*inverse,p.y*inverse};}return p;}
// 0x000000014026D1B0
void sub_000000014026D1B0(Object* self,const Point* direction,float time){if(time!=0.0f&&(self->time==0.0f||(self->time-time>0.2f&&self->direction.x*direction->x+self->direction.y*direction->y<0.0f)))self->history=g_0000000141EFA878;auto normalized=Normalize(*direction);self->direction.x=normalized.x;self->direction.y=normalized.y;self->time=time;}
