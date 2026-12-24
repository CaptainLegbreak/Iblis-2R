// Actual full source now corroborated: Codex ItemMods.cpp2393 PropertyFunc18; ordinary table18.
// New hypothesis relative to prior inferred Clamp attempt: original repeated nested D2_MIN/MAX expressions.
struct Unit;
struct StatList;
struct Record_1400DD5D0;
Record_1400DD5D0* sub_00000001400DD5D0(unsigned char,int); // 0x1400DD5D0
StatList* sub_0000000140283DB0(Unit*,Unit*,int,int); // 0x140283DB0
int STATLIST_SetStatValue(unsigned char,StatList*,int,int,unsigned short); // 0x14020E3E0
struct Input{int unused,chance,min,max;};
#define D2_MIN(a,b) ((a)<(b)?(a):(b))
#define D2_MAX(a,b) ((a)>(b)?(a):(b))
// 0x140289420
int sub_0000000140289420(unsigned char version,int type,Unit* owner,Unit* target,const Input* input,int set,short stat,int layer,int value,int state,int flags,Unit* targetUnit){if(!input)return 0;if(!sub_00000001400DD5D0(version,stat))return 0;int chance=input->chance;int min=input->min+256;int max=input->max+256;chance=D2_MIN(D2_MAX(chance,0),3);min=D2_MIN(D2_MAX(min,0),1023);max=D2_MIN(D2_MAX(max,0),1023);auto list=sub_0000000140283DB0(owner,target,state,flags);if(!list)return 0;STATLIST_SetStatValue(version,list,stat,chance+4*(min+(max<<10)),0);return max;}
