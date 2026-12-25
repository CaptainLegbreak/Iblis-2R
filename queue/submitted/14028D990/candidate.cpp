#include "D2Assert.h"
struct Object_1401B5340;
// non-original: model the observed 0x50-byte initialized context prefix. The shared second dispatch entry can read an extended context; its unseen tail is not storage in this wrapper.
struct StatFormulaContext {
 virtual int Evaluate(void*,int); // 0x000000014028D980
 virtual void EvaluateOther(bool,bool); // 0x000000014028D1D0
 Object_1401B5340* owner0;Object_1401B5340* owner1;Object_1401B5340* owner2;void* stats;Object_1401B5340* owner4;Object_1401B5340* owner5;Object_1401B5340* owner6;
 int index;bool enabled;void* stats2;
 void BindOwner(Object_1401B5340* owner){owner0=owner;owner2=owner;owner4=owner;owner5=owner;}
 void BindOperands(Object_1401B5340* owner,void* s){owner1=owner;stats=s;owner6=owner;}
 StatFormulaContext(Object_1401B5340* owner,void* s):enabled(true),stats2(s){index=0;BindOwner(owner);BindOperands(owner,s);}
};
extern const unsigned char g_000000014156FBF0[]; // 0x000000014156FBF0
int void_vtable(); // 0x0000000140078600
// iblis: differs the callback that returns 0; the link folded it with entt's
using FormulaCallback_14028D990=int(*)(unsigned char,int,void*);
struct sub_14028D200_Data;
struct SkillFormulaContext;
int sub_0000000140762700(unsigned char,const unsigned char*,int,int(*)(void*,unsigned char,sub_14028D200_Data*),const void*,int,SkillFormulaContext*);   // 0x0000000140762700
struct Tables {char pad00[0x228];const unsigned char* code;unsigned long long count;};
struct D2DataTablesSlotStrc {Tables* tables;void* unused;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141D259C0
// Evaluates a stat formula using the guarded, verified two-slot context ABI.
// 0x000000014028D990
int sub_000000014028D990(unsigned char version,Object_1401B5340* owner,void* stats,unsigned offset){
 D2_ASSERT(version>=1 && version<=3);auto tables=g_aDataTables[version].tables;if(offset>=tables->count)return 0;
 StatFormulaContext context(owner,stats);
 // non-original: adapt the canonical no-argument zero stub to the three-argument evaluator callback ABI; the stub ignores every register argument.
 auto callback=reinterpret_cast<FormulaCallback_14028D990>(void_vtable);
 return sub_0000000140762700(version, tables->code+offset, int(tables->count)-offset, reinterpret_cast<int(*)(void*,unsigned char,sub_14028D200_Data*)>(callback), g_000000014156FBF0, 9, (SkillFormulaContext*)&context);
}
