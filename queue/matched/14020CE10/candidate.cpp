struct Skill_14020CE10;
struct SkillsRecord_14020CE10{short skillId;};
struct Record_140078600;
Record_140078600* sub_0000000140078600(unsigned char nType, int nId);   // 0x0000000140078600
void sub_0000000140207B30(unsigned char,void*,Skill_14020CE10*,SkillsRecord_14020CE10*,int,int*,int*,int*,int*); // 0x0000000140207B30
// Inferred SkillDesc forwarding wrapper. Codex SkillDesc null-skill/record checks and record lookup reviewed; no direct counterpart identified.
// 0x000000014020CE10
void sub_000000014020CE10(unsigned char version,void* unit,Skill_14020CE10* skill,SkillsRecord_14020CE10* record,int level,int* a,int* b,int* c,int* d){
 if(!skill)return;
 if(record && ((void*)sub_0000000140078600(version, record->skillId)))sub_0000000140207B30(version,unit,skill,record,level,a,b,c,d);
}
