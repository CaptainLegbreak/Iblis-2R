#include <intrin.h>
#include "D2Assert.h"
struct D2GameStrc;
struct Monster;
struct D2UnitStrc {int dwUnitType;unsigned dwClassId;int dwUnitId;int mode;Monster* data;char pad18[0x9a];unsigned short token;char padB4[4];D2UnitStrc* related;char padC0[0x64];unsigned flags,flags2;};
D2UnitStrc* sub_000000014032BC80(D2GameStrc*,int,int); // 0x000000014032BC80
struct OwnerInfo {char pad[0x60];D2GameStrc* game;int id,type;};
struct Monster {char pad[0x38];OwnerInfo* owner;};
inline int Dead(D2UnitStrc* u){if(!u||u->flags&0x10000)return 1;switch(u->dwUnitType){case 0:return u->mode==0||u->mode==17;case 1:return u->mode==0||u->mode==12;default:return (u->flags2&0x4000000)!=0;}}
inline D2UnitStrc* Owner(D2UnitStrc* u){if(u&&u->dwUnitType==1){auto data=u->data;if(data){auto info=data->owner;if(info&&info->game)return sub_000000014032BC80(info->game,info->type,info->id);}}return nullptr;}
// 0x00000001402EF8F0
bool sub_00000001402EF8F0(D2UnitStrc* owner,D2UnitStrc* unit){if(Dead(unit))return false;
// non-original: zero-code compiler boundary retains the separately observed owner-accessor type guard.
_ReadWriteBarrier();return Owner(unit)==owner;}
