struct Point{float x,y;};
// Ray/segment intersection reconstructed from retail scalar arithmetic; Point values use the observed eight-byte aggregate ABI.
// 0x00000001402A6D40
bool sub_00000001402A6D40(const Point origin,const Point direction,const Point start,Point end,Point*out){Point from=start;Point delta={end.x-from.x,end.y-from.y};float det=delta.x*direction.y-delta.y*direction.x;if(det==0.0f)return false;float left=(origin.x-from.x)*direction.y;float right=(from.y-origin.y)*direction.x;float t=(right+left)/det;if(!(t>=0.0f&&t<=1.0f))return false;delta.x*=t;delta.y*=t;end.x=delta.x+from.x;end.y=delta.y+from.y;float u;Point hit=end;if(direction.x==0.0f)u=(hit.y-origin.y)/direction.y;else u=(hit.x-origin.x)/direction.x;if(!(u>=0.0f))return false;*out=hit;return true;}
