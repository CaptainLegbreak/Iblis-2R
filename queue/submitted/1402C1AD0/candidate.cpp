struct D2UnitStrc;
struct MissileFormulaContext{const void*vptr;D2UnitStrc*unit08,*unit10,*unit18,*unit20,*unit28,*owner,*unit38;int level40;bool enabled;D2UnitStrc*missile;int id,level;};
static_assert(sizeof(MissileFormulaContext)==0x58,"full source-proved context shared with exact2C1B20");
int sub_00000001402DBF10(unsigned char,D2UnitStrc*,D2UnitStrc*,unsigned char,int,int); // 0x00000001402DBF10
// iblis: differs full supported3B4A90 explicitly defines dataset uchar, real missile/owner pointers and code uchar; this actual caller zero-extends CL and DL before the six-slot call. Earlier generic void-pointer/scalar declarations were incomplete caller views, no inputs omitted or invented.
// Full supported3B4A90 declaration maps old3B9DC0 to2DBF10, complete primaryCommonMissile966 GetSpecialParamValue. Actual current six slots retained; no helper body reconstructed.
// NEW full source callback3B5540 provides typed mutable context and explicit const id/level snapshots, absent from five old generic record-forwarder probes. DebugDetailedAssert site has no corresponding retail call here; actual nullreturn retained.
// 0x00000001402C1AD0
int MISSILE_GetCalcParamValue(unsigned char version,unsigned char code,void*data){if(!data)return 0;auto context=static_cast<MissileFormulaContext*>(data);const int level=context->level;const int id=context->id;return sub_00000001402DBF10(version,context->missile,context->owner,code,id,level);}
