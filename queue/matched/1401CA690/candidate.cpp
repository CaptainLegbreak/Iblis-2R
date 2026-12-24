struct Unit;struct SkillDesc{char pad[0x284];unsigned char element;};
int sub_000000014024C5B0(unsigned char,Unit*,int,int,int); // 0x000000014024C5B0
int SKILLS_GetMaxElemDamage(unsigned char,Unit*,int,int,int); // 0x000000014024C840
void sub_00000001401CA5A0(char*,int,int,int,unsigned short); // 0x00000001401CA5A0
// 0x00000001401CA690
void sub_00000001401CA690(unsigned char version,Unit* unit,char* output,int skill,SkillDesc* desc,int level,unsigned short label){int minimum=sub_000000014024C5B0(version,unit,skill,level,1);int maximum=SKILLS_GetMaxElemDamage(version,unit,skill,level,1);if(minimum||maximum)sub_00000001401CA5A0(output,minimum>>8,maximum>>8,desc->element,label);}
