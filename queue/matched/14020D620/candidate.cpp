struct Unit;struct SkillDesc{char pad[0x284];unsigned char element;};
int sub_0000000140293570(unsigned char,Unit*,int,int,int); // 0x0000000140293570
int SKILLS_GetMaxElemDamage(unsigned char,Unit*,int,int,int); // 0x0000000140293800
void sub_000000014020D530(char*,int,int,int,unsigned short); // 0x000000014020D530
// 0x000000014020D620
void sub_000000014020D620(unsigned char version,Unit* unit,char* output,int skill,SkillDesc* desc,int level,unsigned short label){int minimum=sub_0000000140293570(version,unit,skill,level,1);int maximum=SKILLS_GetMaxElemDamage(version,unit,skill,level,1);if(minimum||maximum)sub_000000014020D530(output,minimum>>8,maximum>>8,desc->element,label);}
