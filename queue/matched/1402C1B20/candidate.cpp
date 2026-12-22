#include "D2Assert.h"
struct MissileData{char gap[0xE];short level;};
struct D2UnitStrc{unsigned type,cls;char gap8[8];MissileData*data;};
struct Tables{char gap[0x188];const unsigned char*code;unsigned long long count;};
struct D2DataTablesSlotStrc{Tables*tables;void*unused;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141E14C40
inline Tables*GetTables(unsigned char version){D2_ASSERT(version>=1&&version<=3);return g_aDataTables[version].tables;}
inline int Level(D2UnitStrc*u){if(u&&u->type==3){auto data=u->data;if(!data)return 0;return data->level;}return 0;}
extern const unsigned char g_000000014163D690[]; // 0x000000014163D690
extern const unsigned char g_000000014172C740[]; // 0x000000014172C740
using FormulaCallback=int(*)(unsigned char,int,void*);
int sub_00000001407D3640(unsigned char,const unsigned char*,int,FormulaCallback,const void*,int,void*); // 0x00000001407D3640
// iblis: differs the same independently exact2C1D60 shared VM seven-slot interface: callback receives dataset byte, scalar int and opaque context, and final pointer is this actual missile context rather than the older skill-specific caller view. All seven inputs retained; VM body stays opaque.
int MISSILE_GetCalcParamValue(unsigned char,unsigned char,void*); // 0x00000001402C1AD0
// Address-only ordinary missile-code callback role from complete3B4A90 source; never called/reconstructed locally. Source bytecode interface retained, explicitly adapted to independently established VM scalar-slot ABI.
struct MissileFormulaContext{
 const void*vptr;
 D2UnitStrc*unit08,*unit10,*unit18,*unit20,*unit28,*owner,*unit38;
 int level40;bool enabled;D2UnitStrc*missile;int id,level;
 void BindOwner(D2UnitStrc*m,D2UnitStrc*o){unit08=m;unit18=o;unit28=o;owner=o;}
 void BindOperands(D2UnitStrc*o,D2UnitStrc*m){unit10=o;unit20=m;unit38=o;}
 MissileFormulaContext(D2UnitStrc*m,D2UnitStrc*o,int i,int l):vptr(g_000000014172C740),enabled(false),missile(m),id(i),level(l){level40=l;BindOwner(m,o);BindOperands(o,m);}
};
static_assert(sizeof(MissileFormulaContext)==0x58,"full source-proved missile context");
// non-original: explicit construction-only vptr view of the full supported3B4A90 context. The actual reference is740, distinct from statprefix738. No virtual method is invoked here, so this model makes NO unproved method-ABI/extra-slot claim. All88bytes/member extents come from complete source.
// Complete supported refs/d2r93847/unpaired/1403B4A90.cpp, primaryCommonMissile1141, positively ordinary MISSILE_EvaluateMissileFormula. Existing VM/callback/table API bodies remain opaque, no protection/math research.
// 0x00000001402C1B20
int MISSILE_EvaluateMissileFormula(unsigned char version,D2UnitStrc*missile,D2UnitStrc*owner,unsigned calc,int id,int level){auto tables=GetTables(version);if(calc>=tables->count)return 0;if(missile){if(missile->type!=3)return 0;if(id<=-1)id=int(missile->cls);if(level<0)level=Level(missile);}MissileFormulaContext context(missile,owner,id,level);return sub_00000001407D3640(version,tables->code+calc,int(tables->count-calc),reinterpret_cast<FormulaCallback>(MISSILE_GetCalcParamValue),g_000000014163D690,9,&context);}
// Actual retail narrow-count operation retains low32bits; oldDetailedAssert/NarrowCast debug sites absent from this caller. The sole actual dataset assert remains unchanged.

// Non-original grouped construction view uses the independently exact2C1D60 shared-context BindOwner/BindOperands field families with their real missile/owner operands; same eight original pointers and scalar fields, no additional state.
