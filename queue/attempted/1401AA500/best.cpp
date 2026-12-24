#include "D2Assert.h"
// Complete primary Client/UNIT/MonUnique983 StateMissileSplit, validated ClientUMOD29/4.
struct Data {char prefix[0xC];short skill,level;char gap10[0xA];unsigned short flags;};
struct Path {unsigned short fracX,x,fracY,y;char gap8[8];union{struct{int staticX,staticY;};struct{unsigned short firstX,firstY;};};};
struct D2UnitStrc {int type,cls;unsigned id;int mode;Data*data;char gap18[0x20];Path*path;char gap40[0xEC];int castId;};
struct Unit_14006EC60;struct Unit;
Unit*sub_000000014006EC60(Unit_14006EC60*); // 0x14006EC60
struct Unit_140076480;struct Room_140076480;
Room_140076480*sub_0000000140076480(Unit_140076480*); // 0x140076480
// Existing canonical Room label projects the identical returned Path+70 pointer to actual target Unit, proven by full primary and independent exact201C50 callers. API stays opaque.
struct Record_1400DD730;struct Row {char prefix[0x25];unsigned char flags;};
Record_1400DD730*sub_00000001400DD730(unsigned char,int); // 0x1400DD730
D2UnitStrc*sub_0000000140132810(D2UnitStrc*,int,int,int,int,int,int,int,int); // 0x140132810
inline unsigned char Version(D2UnitStrc*u){return u?reinterpret_cast<unsigned char*>(u)[0x1BD]:0;}
__forceinline int PathX(Path*p){D2_ASSERT(p);return p->x;}
__forceinline int PathY(Path*p){D2_ASSERT(p);return p->y;}
__forceinline int X(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->path->staticX;default:if(u->path)return PathX(u->path);return 0;}}
__forceinline int Y(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->path->staticY;default:if(u->path)return PathY(u->path);return 0;}}
inline int Skill(D2UnitStrc*u){if(u&&u->type==3){auto d=u->data;if(!d)return 0;return d->skill;}return 0;}
inline int Level(D2UnitStrc*u){if(u&&u->type==3){auto d=u->data;if(!d)return 0;return d->level;}return 0;}
// 0x1401AA500
void sub_00000001401AA500(D2UnitStrc*u,int state,int active){if(!active||!u||u->type!=3)return;int id=u->cls;auto owner=reinterpret_cast<D2UnitStrc*>(sub_000000014006EC60(reinterpret_cast<Unit_14006EC60*>(u)));if(!owner)return;auto row=reinterpret_cast<Row*>(sub_00000001400DD730(Version(u),id));if(!row||(row->flags&0x10))return;if(owner->type==1&&owner->data&&(owner->data->flags&0x80))return;D2_ASSERT(u->type!=5);auto path=u->path;auto target=reinterpret_cast<D2UnitStrc*>(sub_0000000140076480(reinterpret_cast<Unit_140076480*>(owner)));int x,y;if(!target){x=path->firstX;y=path->firstY;}else{x=X(target);y=Y(target);}int dx=X(owner)-x;int dy=Y(owner)-y;if(dx<0)dx=-1;else if(dx>0)dx=1;if(dy<0)dy=-1;else if(dy>0)dy=1;switch(id){case 63:case 64:case 65:case 66:dy=0;dx=0;break;}if(owner->type==1&&owner->data)owner->data->flags|=0x80;
int firstCast=u->castId;int firstLevel=Level(u);int firstSkill=Skill(u);sub_0000000140132810(owner,id,x-dy,y+dx,firstSkill,firstLevel,firstCast,0,0);
int secondCast=u->castId;int secondLevel=Level(u);int secondSkill=Skill(u);sub_0000000140132810(owner,id,x+dy,y-dx,secondSkill,secondLevel,secondCast,0,0);
if(owner->type==1&&owner->data)owner->data->flags&=~0x80;}
