// COMPOSIT_IsWeaponBowOrXBow, Codex0064F460: mode starts at -1 before inventory getter.
struct Unit {unsigned type;unsigned classId;char pad08[4];int mode;char pad10[0x30];void* sequence;char pad48[0x10];int sequenceMode;char pad5C[0xcc];unsigned flags;char pad12C[0x91];unsigned char version;};
void* GetPlayerData(Unit*); // 0x000000014027D6D0
struct Unit2D69D0;
void sub_0000000140293F90(Unit2D69D0*,int*,int*,int*);   // 0x0000000140293F90
void sub_00000001402D6AE0(Unit*,unsigned,unsigned,int,void*,int*,unsigned char); // 0x00000001402D6AE0
inline int GetMode(Unit* u){if(u->type<=1&&u->sequence)return u->sequenceMode;return u->mode;}
// 0x00000001402D7410
int sub_00000001402D7410(Unit* unit){int result=0;int mode=-1;auto player=GetPlayerData(unit);if(unit){unsigned type=unit->type;unsigned id=unit->classId;mode=GetMode(unit);if(unit->flags&8)sub_0000000140293F90((Unit2D69D0*)unit, (int*)&type, (int*)&id, &mode);sub_00000001402D6AE0(unit,type,id,mode,player,&result,unit->version);if(result==1||result==7)return 1;}return 0;}
