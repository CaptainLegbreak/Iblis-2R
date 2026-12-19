// Actual full source now corroborated: Codex ItemMods.cpp2393 PropertyFunc18; ordinary table18.
// New hypothesis relative to prior inferred Clamp attempt: original repeated nested D2_MIN/MAX expressions.
struct Unit;
struct StatList;
struct Record_1400F94C0;
Record_1400F94C0* sub_00000001400F94C0(unsigned char,int); // 0x1400F94C0
StatList* sub_00000001402CD720(Unit*,Unit*,int,int); // 0x1402CD720
int STATLIST_SetStatValue(unsigned char,StatList*,int,int,unsigned short); // 0x140254220
struct Input{int unused,chance,min,max;};
#define D2_MIN(a,b) ((a)<(b)?(a):(b))
#define D2_MAX(a,b) ((a)>(b)?(a):(b))
// 0x1402D2C60
int sub_00000001402D2C60(unsigned char version,int type,Unit* owner,Unit* target,const Input* input,int set,short stat,int layer,int value,int state,int flags,Unit* targetUnit){if(!input)return 0;if(!sub_00000001400F94C0(version,stat))return 0;int chance=input->chance;int min=input->min+256;int max=input->max+256;chance=D2_MIN(D2_MAX(chance,0),3);min=D2_MIN(D2_MAX(min,0),1023);max=D2_MIN(D2_MAX(max,0),1023);auto list=sub_00000001402CD720(owner,target,state,flags);if(!list)return 0;STATLIST_SetStatValue(version,list,stat,chance+4*(min+(max<<10)),0);return max;}
