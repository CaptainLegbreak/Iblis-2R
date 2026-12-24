struct Rect{int x,y,w,h;};struct Choice{int skip;int rest[5];};extern const Choice g_choices[]; // 0x0000000141570ABC
// Prefix view: variable Rect storage follows the observed eight-byte header.
inline const Rect& At(const void*storage,long long index){return reinterpret_cast<const Rect*>(static_cast<const unsigned char*>(storage)+8)[index];}
inline bool Overlap(const Rect&a,const Rect&b){int dx,dy;if(b.x<a.x)dx=a.x-b.w-b.x;else dx=b.x-a.w-a.x;if(b.y<a.y)dy=a.y-b.h-b.y;else dy=b.y-a.h-a.y;return dx<0&&dy<0;}
// 0x00000001402AF520
int sub_00000001402AF520(const void*storage,int count){const long long length=count;if(count>0){long long skip=g_choices[length].skip;long long i=0;do{if(i!=skip&&Overlap(At(storage,i),At(storage,length)))return 0;}while(++i<length);}return 1;}
