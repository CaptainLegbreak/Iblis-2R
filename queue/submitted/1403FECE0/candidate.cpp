// Missile timing check: when the missile's owner and the target exist and the missile's stored frame is at least 10
// frames behind the game's, but no more than the skill's elemental length, the effect is applied to the target for
// that many frames (returns 2); otherwise returns 1.
struct D2GameStrc{char gap[0x106];unsigned char version;char gap107[0x170-0x107];int frame;};
struct MissileData{char gap[0xc];short skill,level,totalFrames;char gap12[2];float currentFrame;};
struct D2UnitStrc{int type,classId,id,mode;MissileData* missileData;char gap18[0xd0];int ownerType,ownerId;char gapF0[0x34];unsigned flags;unsigned flagsEx,context;};
D2UnitStrc* sub_00000001403772D0(D2GameStrc*,int,int); // 0x00000001403772D0
struct Object_1402019A0;
int sub_0000000140293A70(unsigned char version,Object_1402019A0*unit,int id,int level); // 0x0000000140293A70
void sub_00000001404681D0(D2GameStrc* pGame, D2UnitStrc* pOwner, D2UnitStrc* pTarget, int nFrames, int nSkill, int nLevel, unsigned nContext);   // 0x00000001404681D0
inline D2UnitStrc* SUNIT_GetOwner(D2GameStrc*g,D2UnitStrc*u){if(!u)return nullptr;if(!(u->flagsEx&0x400))return nullptr;return sub_00000001403772D0(g,u->ownerType,u->ownerId);}
inline int MISSILE_GetSkill(D2UnitStrc*u){if(u&&u->type==3){auto data=u->missileData;if(!data)return 0;return data->skill;}return 0;}
inline int MISSILE_GetLevel(D2UnitStrc*u){if(u&&u->type==3){auto data=u->missileData;if(!data)return 0;return data->level;}return 0;}
// non-original: physical nullable member-view of actual optional missile target coordinates30/34; unsigned-address arithmetic retains native nullablefield test.
inline int* TargetField(D2UnitStrc*u,unsigned offset){if(!u||u->type!=3)return nullptr;auto data=u->missileData;if(!data)return nullptr;return reinterpret_cast<int*>(reinterpret_cast<unsigned long long>(data)+offset);}
inline int TargetX(D2UnitStrc*u){auto p=TargetField(u,0x30);if(!p)return 0;return *p;}

// 0x00000001403FECE0
int sub_00000001403FECE0(D2GameStrc* pGame, D2UnitStrc* pMissile, D2UnitStrc* pTarget)
{
    D2UnitStrc* pOwner = SUNIT_GetOwner(pGame, pMissile);
    if (!pOwner || !pTarget)
        return 1;
    const int nSkill = MISSILE_GetSkill(pMissile);
    const int nLevel = MISSILE_GetLevel(pMissile);
    const int nFrames = TargetX(pMissile) - pGame->frame;
    if (nFrames < 10 || nFrames > sub_0000000140293A70(pGame->version, (Object_1402019A0*)pOwner, nSkill, nLevel))
        return 1;
    sub_00000001404681D0(pGame, pOwner, pTarget, nFrames, nSkill, nLevel, pMissile->context);
    return 2;
}
