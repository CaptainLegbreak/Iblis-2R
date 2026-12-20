// Full Maze.cpp300 / DrlgRoom.cpp382 geometry; current x64 argument order is newRoom, sourceRoom, direction.
struct Coord{int x,y,w,h;};
struct Room; struct Level;
struct Orth{Room*room;int direction;int padC;int count;int pad14;Coord*box;Orth*next;};
struct Room{Orth*orth;char gap8[0x40];Room*next;char gap50[0x10];Coord coord;char gap70[0x20];Level*level;};
struct Level{char gap0[0x10];Room*first;char gap18[0x14];int width,height;char gap34[0x1C4];int id;};
template<class T>__forceinline const T& Max(const T&a,const T&b){return a<=b?b:a;}
template<class T>__forceinline const T& Min(const T&a,const T&b){return a>=b?b:a;}
__forceinline int Separate(Coord*a,Coord*b,int margin){int dx;if(a->x<b->x)dx=b->x-a->w-a->x;else dx=a->x-b->w-b->x;int dy;if(a->y<b->y)dy=b->y-a->h-a->y;else dy=a->y-b->h-b->y;return dx>=margin||dy>=margin;}
__forceinline int NotOverlap(Level*l,Room*r,Room*ignored,int margin){for(Room*p=l->first;p;p=p->next){if(p!=r&&p!=ignored){if(!Separate(&r->coord,&p->coord,margin))return 0;}}return 1;}
// Modern local extent limit: level107/28 exempt; dimensions and room chain are already established gameplay fields.
__forceinline int Fits(Level*l,Room*r){if(l->id!=107&&l->id!=28){Room*p=l->first;int right=p->coord.x+p->coord.w,bottom=p->coord.y+p->coord.h,left=p->coord.x,top=p->coord.y;for(;p;p=p->next){right=Max(p->coord.x+p->coord.w,right);bottom=Max(p->coord.y+p->coord.h,bottom);left=Min(p->coord.x,left);top=Min(p->coord.y,top);}right=Max(r->coord.x+r->coord.w,right);left=Min(r->coord.x,left);if(right-left>l->width)return 0;bottom=Max(r->coord.y+r->coord.h,bottom);top=Min(r->coord.y,top);if(bottom-top>l->height)return 0;}return 1;}
// 0x00000001402EF980
int sub_00000001402EF980(Room*n,Room*r,int direction){Coord*c=&n->coord;
switch(direction){case 0:c->x=r->coord.x-r->coord.w;c->y=r->coord.y;break;case 1:c->x=r->coord.x;c->y=r->coord.y-r->coord.h;break;case 2:c->x=r->coord.x+r->coord.w;c->y=r->coord.y;break;case 3:c->x=r->coord.x;c->y=r->coord.y+r->coord.h;break;case 4:c->x=r->coord.x-r->coord.w;c->y=r->coord.y-r->coord.h;break;case 5:c->x=r->coord.x+r->coord.w;c->y=r->coord.y-r->coord.h;break;case 6:c->x=r->coord.x+r->coord.w;c->y=r->coord.y+r->coord.h;break;case 7:c->x=r->coord.x-r->coord.w;c->y=r->coord.y+r->coord.h;break;default:break;}
if(!Fits(n->level,n))return 0;
for(Orth*o=r->orth;o;o=o->next){if(!Separate(c,o->box,0))return 0;}
return NotOverlap(n->level,n,r,0);}


