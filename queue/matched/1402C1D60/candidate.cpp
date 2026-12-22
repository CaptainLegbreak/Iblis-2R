#include "D2Assert.h"
struct Object_1402019A0;
// non-original: model the observed 0x50-byte initialized context prefix. The shared second dispatch entry can read an extended context; its unseen tail is not storage in this wrapper.
struct StatFormulaContext {
 virtual int Evaluate(void*,int); // 0x00000001402C1D50
 virtual void EvaluateOther(bool,bool); // 0x00000001402C1AA0
 Object_1402019A0* owner0;Object_1402019A0* owner1;Object_1402019A0* owner2;void* stats;Object_1402019A0* owner4;Object_1402019A0* owner5;Object_1402019A0* owner6;
 int index;bool enabled;void* stats2;
 void BindOwner(Object_1402019A0* owner){owner0=owner;owner2=owner;owner4=owner;owner5=owner;}
 void BindOperands(Object_1402019A0* owner,void* s){owner1=owner;stats=s;owner6=owner;}
 StatFormulaContext(Object_1402019A0* owner,void* s):enabled(true),stats2(s){index=0;BindOwner(owner);BindOperands(owner,s);}
};
extern const unsigned char g_000000014163D690[]; // 0x000000014163D690
int sub_0000000140087430(); // 0x0000000140087430
using FormulaCallback_1402C1D60=int(*)(unsigned char,int,void*);
struct sub_1402C15D0_Data;
struct SkillFormulaContext;
int sub_00000001407D3640(unsigned char,const unsigned char*,int,int(*)(void*,unsigned char,sub_1402C15D0_Data*),const void*,int,SkillFormulaContext*);   // 0x00000001407D3640
struct Tables {char pad00[0x260];const unsigned char* code;unsigned long long count;};
struct D2DataTablesSlotStrc {Tables* tables;void* unused;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141E14C40
// Evaluates a stat formula using the guarded, verified two-slot context ABI.
// 0x00000001402C1D60
int sub_00000001402C1D60(unsigned char version,Object_1402019A0* owner,void* stats,unsigned offset){
 D2_ASSERT(version>=1 && version<=3);auto tables=g_aDataTables[version].tables;if(offset>=tables->count)return 0;
 StatFormulaContext context(owner,stats);
 // non-original: adapt the canonical no-argument zero stub to the three-argument evaluator callback ABI; the stub ignores every register argument.
 auto callback=reinterpret_cast<FormulaCallback_1402C1D60>(sub_0000000140087430);
 return sub_00000001407D3640(version, tables->code+offset, int(tables->count)-offset, reinterpret_cast<int(*)(void*,unsigned char,sub_1402C15D0_Data*)>(callback), g_000000014163D690, 9, (SkillFormulaContext*)&context);
}
