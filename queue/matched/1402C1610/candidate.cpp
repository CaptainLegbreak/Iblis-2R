#include "D2Assert.h"
struct Object_1402019A0;
struct SkillFormulaContext {
 virtual void* Evaluate(bool,void*); // 0x00000001402C15A0
 virtual void EvaluateOther(unsigned char,unsigned char); // 0x00000001402C20A0
 Object_1402019A0* owner0;Object_1402019A0* owner1;Object_1402019A0* owner2;Object_1402019A0* owner3;Object_1402019A0* owner4;Object_1402019A0* owner5;Object_1402019A0* owner6;
 int level;bool enabled;int skillId,skillLevel;
 void BindOwner(Object_1402019A0* owner){owner0=owner;owner2=owner;owner4=owner;owner5=owner;}
 void BindOperands(Object_1402019A0* owner){owner1=owner;owner3=owner;owner6=owner;}
 SkillFormulaContext(Object_1402019A0* owner,int id,int lvl):enabled(false),skillId(id),skillLevel(lvl){level=lvl;BindOwner(owner);BindOperands(owner);}

};
extern const unsigned char g_000000014163D690[]; // 0x000000014163D690
struct sub_1402C15D0_Data;
int sub_00000001402C15D0(void*,unsigned char,sub_1402C15D0_Data*); // 0x00000001402C15D0
int sub_00000001407D3640(unsigned char,const unsigned char*,int,int(*)(void*,unsigned char,sub_1402C15D0_Data*),const void*,int,SkillFormulaContext*); // 0x00000001407D3640
struct Tables {char pad00[0x138];const unsigned char* code;unsigned long long count;};
struct D2DataTablesSlotStrc {Tables* tables;void* unused;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141E14C40
// Two virtual slots verified from guarded retail vtable data and covered method bodies. No explicit vtable pointer model.
// 0x00000001402C1610
int sub_00000001402C1610(unsigned char version,Object_1402019A0* unit,int offset,int id,int level){D2_ASSERT(version>=1&&version<=3);auto tables=g_aDataTables[version].tables;unsigned calc=offset;if(calc>=tables->count)return 0;SkillFormulaContext context(unit,id,level);return sub_00000001407D3640(version,tables->code+calc,int(tables->count)-calc,sub_00000001402C15D0,g_000000014163D690,9,&context);}
