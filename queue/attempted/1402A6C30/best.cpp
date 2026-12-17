#include <cmath>
#include <xmmintrin.h>
struct FloatPoint{float x,y;};struct PathPoint{unsigned short x,y;};
// Hardware square-root model is equivalent for a sum of squares (nonnegative or NaN).
inline FloatPoint Normalize(FloatPoint value){float length=_mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(value.x*value.x+value.y*value.y)));float inv=1.0f/length;return{inv*value.x,inv*value.y};}
// Finds the first path point whose normalized offset lies in the direction cone.
// 0x00000001402A6C30
int sub_00000001402A6C30(FloatPoint direction,PathPoint origin,const PathPoint*points,int end,int start,float angle){float threshold=::cosf(angle);if(start>=end)return -1;for(int i=start;i<end;++i){FloatPoint delta={float(int(points[i].x)-origin.x),float(int(points[i].y)-origin.y)};FloatPoint normalized=Normalize(delta);if(normalized.x*direction.x+normalized.y*direction.y>=threshold)return i;}return -1;}
