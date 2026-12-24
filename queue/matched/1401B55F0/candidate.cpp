struct Unit{unsigned type;};struct Unit_14006C8A0;struct Room_14006C8A0;
Room_14006C8A0*sub_000000014006C8A0(Unit_14006C8A0*); // 0x14006C8A0
// Ordinary canonical API kept opaque, including all downstream protected helpers.
// Verified1B7730 independently uses this returned prefix as actual Unit type/path.
inline unsigned Type(Unit*u){if(u)return u->type;return 6;}
// Full primary SkillDesc4039 IsTargetPlayerOrMonster, source three formals retained.
// 0x1401B55F0
int sub_00000001401B55F0(Unit*u,int unusedId,int unusedLevel){auto target=reinterpret_cast<Unit*>(sub_000000014006C8A0(reinterpret_cast<Unit_14006C8A0*>(u)));if(target){if(Type(target)==1||Type(target)==0)return 1;}return 0;}

