struct Path{unsigned short pad,x,pad2,y;char pad3[8];int staticX,staticY;};
struct Record{char pad[0xfa];unsigned char usable;};struct ObjectData{Record* record;};struct D2UnitStrc{int type,classId,id,mode;ObjectData* data;char pad[0x20];Path* path;};
inline int GetX(D2UnitStrc* u){switch(u->type){case 2:case 4:case 5:return u->path->staticX;default:if(u->path)return u->path->x;return 0;}}
inline int GetY(D2UnitStrc* u){switch(u->type){case 2:case 4:case 5:return u->path->staticY;default:if(u->path)return u->path->y;return 0;}}
struct Search{D2UnitStrc* best;char pad[0x10];int distance;};
int sub_00000001403BAC50(D2UnitStrc*,int,int); // 0x1403BAC50
// 0x1403BC020
int sub_00000001403BC020(void*,D2UnitStrc* source,D2UnitStrc* object,Search* result){if(object&&object->type==2&&object->data->record->usable&&object->mode==0){int y=GetY(source);int x=GetX(source);int distance=sub_00000001403BAC50(object,x,y);if(distance<result->distance){result->best=object;result->distance=distance;}}return 0;}
