// Complete primary Collisn.cpp210, TileLib.cpp160 accessor inlined as retail.
struct Grid{int x,y,width,height,tileX,tileY,tileWidth,tileHeight;unsigned short*mask;};
struct TileEntry{char prefix[0x28];unsigned char flags[25];};
// Non-original boundary retains the ordinary promoted integer complement.
inline int Complement(unsigned char flag){return ~flag;}
// 0x00000001402AA920
void sub_00000001402AA920(Grid*g,void*entry,int x,int y){
 if(g&&g->mask){
  auto flags=static_cast<TileEntry*>(entry)->flags;
  const int width=g->width;
  const int capY=y>0?y:0,endY=y+5,capX=x>0?x:0,endX=x+5;
  auto tmp=&flags[5*(y-capY+4)-x+capX];
  int index=width*capY;
  for(int yy=capY;yy<endY;++yy){auto mask=&g->mask[index];for(int xx=capX;xx<endX;++xx)mask[xx]&=Complement(tmp[xx-capX]);tmp-=5;index+=width;}
 }
}

