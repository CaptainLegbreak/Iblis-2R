struct Path{unsigned short pad,x,pad2,y;char pad3[8];int staticX,staticY;};
struct Record{char pad[0xfa];unsigned char usable;};struct ObjectData{Record* record;};struct D2UnitStrc{int type,classId,id,mode;ObjectData* data;unsigned char act;char pad[0x1f];Path* path;};
inline int GetX(D2UnitStrc* u){switch(u->type){case 2:case 4:case 5:return u->path->staticX;default:if(u->path)return u->path->x;return 0;}}
inline int GetY(D2UnitStrc* u){switch(u->type){case 2:case 4:case 5:return u->path->staticY;default:if(u->path)return u->path->y;return 0;}}
struct Count{D2UnitStrc* best;char pad[0x10];int distance;};
int STATLIST_GetUnitAlignment(D2UnitStrc*); // 0x14020F240
// iblis: differs Actual shared unit prefix; canonical Unit struct name from helper source.
int sub_00000001403BAC50(D2UnitStrc*,int,int); // 0x1403BAC50
// 0x14044A890
int sub_000000014044A890(void*,D2UnitStrc* self,D2UnitStrc* unit,Count* result){if(self!=unit&&unit&&unit->type==1&&!STATLIST_GetUnitAlignment(unit)){if(unit->type==1){if(unit->mode==0)return 0;if(unit->mode==12)return 0;}int y=GetY(unit);int x=GetX(unit);int distance=sub_00000001403BAC50(self,x,y);if(distance<result->distance){result->best=unit;result->distance=distance;}}return 0;}
