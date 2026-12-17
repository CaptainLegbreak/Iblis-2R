struct Unit;
struct StatList;
struct Record_1400F94C0;
Record_1400F94C0* sub_00000001400F94C0(unsigned char,int); // 0x1400F94C0
StatList* sub_00000001402CD720(Unit*,Unit*,int,int); // 0x1402CD720
int sub_0000000140254220(unsigned char,StatList*,int,int,unsigned short); // 0x140254220
struct Input{int unused,chance,min,max;};
inline int Clamp(int value,int maximum){value=value>0?value:0;return value<maximum?value:maximum;}
// 0x1402D2C60
int sub_00000001402D2C60(unsigned char version,void*,Unit* owner,Unit* target,Input* input,void*,short stat,void*,void*,int state,int flags){if(!input)return 0;if(!sub_00000001400F94C0(version,stat))return 0;int chance=input->chance;int min=input->min+256;int max=input->max+256;chance=Clamp(chance,3);min=Clamp(min,1023);max=Clamp(max,1023);auto list=sub_00000001402CD720(owner,target,state,flags);if(!list)return 0;sub_0000000140254220(version,list,stat,chance+4*(min+(max<<10)),0);return max;}
