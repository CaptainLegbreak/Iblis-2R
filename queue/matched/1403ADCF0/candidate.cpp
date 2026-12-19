struct Path{unsigned short pad,x,pad2,y;char pad3[8];int staticX,staticY;};
struct Unit{int type;char pad[0x34];Path* path;};
struct Search{Unit* best;int distance,x,y;char pad[4];int(*predicate)(void*,Unit*);};
struct Context{void* user;char pad[0x10];Search* search;};
inline int GetX(Unit* u){switch(u->type){case 2:case 4:case 5:return u->path->staticX;default:if(u->path)return u->path->x;return 0;}}
inline int GetY(Unit* u){switch(u->type){case 2:case 4:case 5:return u->path->staticY;default:if(u->path)return u->path->y;return 0;}}
// 0x1403ADCF0
int sub_00000001403ADCF0(Context* context,Unit* unit){Search* s=context->search;if(s->predicate&&!s->predicate(context->user,unit))return 0;int x=GetX(unit)-s->x;int y=GetY(unit)-s->y;int distance=x*x+y*y;if(distance<s->distance){s->distance=distance;s->best=unit;}return 1;}
