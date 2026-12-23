
#include <cstdint>

struct Record_1401B7560;
Record_1401B7560* sub_000000014006CD90(uint8_t nVersion, int nId);   // 0x000000014006CD90
struct Object_1402019A0;
int sub_00000001402C1610(unsigned char,Object_1402019A0*,int,int,int); // 0x00000001402C1610
struct Skill_293A70{char pad0[0x2BC];unsigned int length;unsigned int levelLength[3];unsigned int lengthCalc;};
// Actual D2MOO DATATBLS_ApplyRatio body inlined at native call site; unsigned32 products retain native wrap before signed division.
inline int ApplyRatio_293A70(int value,int multiplier,int divisor){if(!divisor)return 0;if(value>0x100000){if(divisor>(value>>4))return (int)((long long)multiplier*value/divisor);return (int)((unsigned int)multiplier*(unsigned int)(value/divisor));}if(multiplier>0x10000){if(divisor>(multiplier>>4))return (int)((long long)multiplier*value/divisor);return (int)((unsigned int)value*(unsigned int)(multiplier/divisor));}return (int)((unsigned int)multiplier*(unsigned int)value)/divisor;}
// Ported from byte-verified Iblis-Codex SKILLS_GetElementalLength00644F20 and D2MOO D2Skills.cpp2827; D2R version argument and record offsets from native. Non-original typed skill-record prefix view.
struct D2UnitStrc;

// 0x0000000140293A70
int sub_0000000140293A70(unsigned char version, D2UnitStrc* pUnit, int id, int level){
    Object_1402019A0* unit = (Object_1402019A0*)pUnit;
auto row=(const Skill_293A70*)((void*)sub_000000014006CD90(version, id));if(!row)return 0;if(level<=0)return 0;int levelLength=0;if(level>16)levelLength=(level-16)*row->levelLength[2]+8*row->levelLength[1]+7*row->levelLength[0];else if(level>8)levelLength=(level-8)*row->levelLength[1]+7*row->levelLength[0];else levelLength=(level-1)*row->levelLength[0];int length=row->length+levelLength;if(row->lengthCalc!=-1){int bonus=sub_00000001402C1610(version,unit,row->lengthCalc,id,level);if(bonus)length+=ApplyRatio_293A70(length,bonus,100);}return length;}



