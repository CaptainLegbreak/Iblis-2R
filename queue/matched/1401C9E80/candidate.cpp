struct Skill_1401C9E80;
struct SkillsRecord_1401C9E80{short skillId;};
struct Record_14006E6C0;
Record_14006E6C0* sub_000000014006E6C0(unsigned char nType, int nId);   // 0x000000014006E6C0
void sub_00000001401C4BA0(unsigned char,void*,Skill_1401C9E80*,SkillsRecord_1401C9E80*,int,int*,int*,int*,int*); // 0x00000001401C4BA0
// Inferred SkillDesc forwarding wrapper. Codex SkillDesc null-skill/record checks and record lookup reviewed; no direct counterpart identified.
// 0x00000001401C9E80
void sub_00000001401C9E80(unsigned char version,void* unit,Skill_1401C9E80* skill,SkillsRecord_1401C9E80* record,int level,int* a,int* b,int* c,int* d){
 if(!skill)return;
 if(record && ((void*)sub_000000014006E6C0(version, record->skillId)))sub_00000001401C4BA0(version,unit,skill,record,level,a,b,c,d);
}
