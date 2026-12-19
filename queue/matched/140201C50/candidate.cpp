struct Unit{unsigned type;};struct Unit_140076480;struct Room_140076480;
Room_140076480*sub_0000000140076480(Unit_140076480*); // 0x140076480
// Ordinary canonical API kept opaque, including all downstream protected helpers.
// Verified1B7730 independently uses this returned prefix as actual Unit type/path.
inline unsigned Type(Unit*u){if(u)return u->type;return 6;}
// Full primary SkillDesc4039 IsTargetPlayerOrMonster, source three formals retained.
// 0x140201C50
int sub_0000000140201C50(Unit*u,int unusedId,int unusedLevel){auto target=reinterpret_cast<Unit*>(sub_0000000140076480(reinterpret_cast<Unit_140076480*>(u)));if(target){if(Type(target)==1||Type(target)==0)return 1;}return 0;}

