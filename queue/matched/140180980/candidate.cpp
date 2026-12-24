struct D2UnitStrc;
int sub_0000000140236A20(D2UnitStrc*); // 0x140236A20
struct Path{unsigned short reserved0,x,reserved4,y;char gap8[8];int staticX,staticY;};struct Unit{unsigned type;char gap4[0x34];Path*path;};
inline int X(Unit*u){switch(u->type){case 2:case 4:case 5:return u->path->staticX;default:return u->path?u->path->x:0;}}
inline int Y(Unit*u){switch(u->type){case 2:case 4:case 5:return u->path->staticY;default:return u->path?u->path->y:0;}}
// Actual referenced local tables decoded through covered original-image profile. Low-byte facing dividedby8 matches native indexing.
// 0x140180980
void sub_0000000140180980(Unit*u,int*outX,int*outY){unsigned index=(unsigned char)sub_0000000140236A20(reinterpret_cast<D2UnitStrc*>(u))>>3;int xs[8]={0,-1,-2,-1,0,1,2,1};int ys[8]={2,1,0,-1,-2,-1,0,1};*outX=X(u)+xs[index];*outY=Y(u)+ys[index];}
