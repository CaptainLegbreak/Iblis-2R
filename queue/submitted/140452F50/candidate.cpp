#include "D2Assert.h"
struct GamePrefix{char gap[0x106];unsigned char version;};struct D2UnitStrc;struct Path{char gap[0x70];D2UnitStrc*target;};struct D2UnitStrc{int type;char gap4[0x34];Path*path;};struct D2SkillsTxt{char gap[0x24d];unsigned char nHitClass;};
void* GetSkill(unsigned char,int); // 0x000000014006CD90
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
void Validate(GamePrefix*,D2UnitStrc*); // 0x0000000140378760
// iblis: differs complete ordinary caller passes gameRCX/unitRDX, not older weak one-formal declaration; opaque unchanged.
inline D2UnitStrc* PATH_GetTargetUnit(Path*p){if(!p)return nullptr;return p->target;}
inline D2UnitStrc* Target(GamePrefix*g,D2UnitStrc*u){Validate(g,u);D2_ASSERT(u);D2_ASSERT(u->type!=5);auto word=reinterpret_cast<unsigned long long>(PATH_GetTargetUnit(u->path));return reinterpret_cast<D2UnitStrc*>(word!=reinterpret_cast<unsigned long long>(u)?word:0);}

char sub_0000000140296EC0(unsigned char nVersion, int* pUnit, void* pTarget, void* pSkillsTxt, int nFlags);   // 0x0000000140296EC0
int sub_00000001403B7810(GamePrefix* pGame, D2UnitStrc* pUnit, int nSkill, int nLevel);   // 0x00000001403B7810

// Starts the skill on the unit's target when the skill may be used on it; 0 when there is no such skill or target.
// 0x0000000140452F50
int sub_0000000140452F50(GamePrefix* pGame, D2UnitStrc* pUnit, int nSkill, int nLevel)
{
    void* pSkill = GetSkill(pGame->version, nSkill);
    if (!pSkill)
        return 0;
    D2UnitStrc* pTarget = Target(pGame, pUnit);
    if (!pTarget || !sub_0000000140296EC0(pGame->version, reinterpret_cast<int*>(pUnit), pTarget, pSkill, 1))
        return 0;
    return sub_00000001403B7810(pGame, pUnit, nSkill, nLevel);
}
