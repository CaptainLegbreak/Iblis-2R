#include "D2Assert.h"
struct Object_1401B5340;
struct SkillFormulaContext {
 virtual void* Evaluate(bool,void*); // 0x000000014028D1D0
 virtual void EvaluateOther(unsigned char,unsigned char); // 0x000000014028D6D0
 Object_1401B5340* owner0;Object_1401B5340* owner1;Object_1401B5340* owner2;Object_1401B5340* owner3;Object_1401B5340* owner4;Object_1401B5340* owner5;Object_1401B5340* owner6;
 int level;bool enabled;int skillId,skillLevel;
 void BindOwner(Object_1401B5340* owner){owner0=owner;owner2=owner;owner4=owner;owner5=owner;}
 void BindOperands(Object_1401B5340* owner){owner1=owner;owner3=owner;owner6=owner;}
 SkillFormulaContext(Object_1401B5340* owner,int id,int lvl):enabled(false),skillId(id),skillLevel(lvl){level=lvl;BindOwner(owner);BindOperands(owner);}

};
extern const unsigned char g_000000014156FBF0[]; // 0x000000014156FBF0
struct sub_14028D200_Data;
int sub_000000014028D200(void*,unsigned char,sub_14028D200_Data*); // 0x000000014028D200
int sub_0000000140762700(unsigned char,const unsigned char*,int,int(*)(void*,unsigned char,sub_14028D200_Data*),const void*,int,SkillFormulaContext*); // 0x0000000140762700
struct Tables {char pad00[0x150];const unsigned char* code;unsigned long long count;};
struct D2DataTablesSlotStrc {Tables* tables;void* unused;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141D259C0
// Two virtual slots verified from guarded retail vtable data and covered method bodies. No explicit vtable pointer model.
// 0x000000014028D340
int sub_000000014028D340(unsigned char version,Object_1401B5340* unit,int offset,int id,int level){D2_ASSERT(version>=1&&version<=3);auto tables=g_aDataTables[version].tables;unsigned calc=offset;if(calc>=tables->count)return 0;SkillFormulaContext context(unit,id,level);return sub_0000000140762700(version,tables->code+calc,int(tables->count)-calc,sub_000000014028D200,g_000000014156FBF0,9,&context);}
