// Complete primary Collisn1651 SetMaskWithPattern; source-controlled footprint callers prove currentrole and full DWORDmask.
struct Grid{int x,y,width,height;char u10[0x10];unsigned short*cells;};struct Room{Room**adjacent;char u8[0x30];Grid*grid;unsigned count;char u44[0x3c];int x,y,width,height;};
Room* Lookup(Room*,int,int); // 0x140255D60
// iblis: differs same actual Room with known collision-grid pointer38 as submitted29DA80 opaque room identity.
void Cross(Room*,int,int,unsigned); // 0x140264E10
// iblis: differs same actual Room prefix alias as independently exact cross-cell set.
struct Rect{int left,top,right,bottom;Rect(int x,int y,int width,int height){left=x-(width>>1);right=left+width-1;top=y-(height>>1);bottom=top+height-1;}};
// non-original geometric value constructor over the same actual four bounds, no extra storage/uses; models actual CreateBoundingBox helper.
void SetRect(Room*,Rect*,int); // 0x1402638A0
// iblis: differs same actual Room and four-int rectangle physical views as canonical Room_140263330/Rect_140264910; nonconst canonical pointer retained.
// Full ordinary recursive rectangle set role from primaryCollisn1091/1116, opaque ABI unchanged.
__forceinline void Cell(Room*r,int x,int y,unsigned mask){r=Lookup(r,x,y);if(r){auto grid=r->grid;if(grid&&grid->cells){x-=grid->x;y-=grid->y;y*=grid->width;grid->cells[(long long)y+x]|=static_cast<unsigned short>(mask);}}}
inline void Big(Room*r,int x,int y,int mask){Rect bounds(x,y,3,3);SetRect(r,&bounds,mask);}
// 0x0000000140264740
void COLLISION_SetMaskWithPattern(Room*r,int x,int y,int pattern,int mask){switch(pattern){case 0:return;case 1:Cross(r,x,y,mask);if(mask)Cell(r,x,y,0x1000);break;case 2:Big(r,x,y,mask);if(mask)Cross(r,x,y,0x1000);break;case 3:Cross(r,x,y,mask);if(mask)Cell(r,x,y,0x2000);break;case 4:Big(r,x,y,mask);if(mask)Cross(r,x,y,0x2000);break;case 5:Cross(r,x,y,mask);break;}}
