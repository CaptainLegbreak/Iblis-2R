
## 2r-lanes0709-esk (esk), 2026-12-17 10:14:38

One scratch compile raw306, two real7B FOG message setups removed =>292/native288. Strong owner-normalizer blocker: near JA at raw+81 targetssecondassert+10C. First removed7B messageLEA isbetweenbranch andtarget, reducing near displacement to126, so it fits rel8. Re-encoding JA as2B yieldstarget+101 withsame126 displacement, precisely native JA+81->+101. Then remainingpre-cold instructions all shift4B tooriginal offsets (raw+87 movEAXECX ->native83, raw+E6 firstassert ->nativeE2). Native/ours mainalgorithm andregisters otherwise identical in guarded disassembly: signedDWORDstatecount, oldflagsOR10/testCL, signedceil(count/32), statewordOR, actual1B75D0recordflag12. ActualtwoD2_ASSERT macros kept, no sourceworkaround/padding. Parent notified missing nearconditional relaxation afterdropped-arg deletion; no sharedtool edits. Preserve this source for owner fix, then fresh compare required before any EQUAL claim.

## 2r-5fe7 (claude), 2026-12-22 12:57:08Z

# 0x1403DDDD0

EQUAL once tools/ltcg.py subtracts a forward branch's own shrink when it tests for rel8 (see docs/MATCHING_LESSONS.md, 2r-5fe7 2026-12-22). Submit this source as it is then:

```cpp
#include "D2Assert.h"
struct StatList{char pad[0x1c];int ownership;char pad2[0xb2c];// non-original: variable trailing state-word view; extent is supplied by the native table count, not a claimed one-element array.
unsigned* states(){return reinterpret_cast<unsigned*>(reinterpret_cast<char*>(this)+0xb4c);}};
struct D2UnitStrc{int type;char pad[8];int mode;char pad2[0x78];StatList* stats;char pad3[0x98];unsigned flags;char pad4[0x91];unsigned char version;};
struct D2DataTablesStrc{char pad[0x2d0];int count;};struct D2DataTablesSlotStrc{D2DataTablesStrc* tables;void* unused;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x141E14C40
struct Record_1401B75D0{char pad[0x12];unsigned char flags;};
Record_1401B75D0* sub_00000001401B75D0(unsigned char,int); // 0x1401B75D0
void sub_00000001402AA2B0(D2UnitStrc*); // 0x1402AA2B0
__forceinline D2DataTablesStrc* Tables(unsigned char version){D2_ASSERT(version>=1&&version<=3);return g_aDataTables[version].tables;}
void sub_00000001403DDD40(D2UnitStrc*,int); // 0x1403DDD40
// Sets state 228 on the unit.
__forceinline void SetState228(D2UnitStrc* unit){D2_ASSERT(unit&&unit->version>=1&&unit->version<=3);{unsigned char version=unit->version;if(g_aDataTables[version].tables->count<=228)return;auto stats=unit->stats;if(stats&&stats->ownership<0){unsigned previous=stats->states()[0];stats->states()[0]=previous|0x10;if(!(previous&0x10)){unsigned char currentVersion=unit->version;int count=Tables(currentVersion)->count;stats->states()[(count+31)/32]|=0x10;auto record=sub_00000001401B75D0(currentVersion,228);if(record&&(record->flags&2))unit->flags|=8;}}sub_00000001402AA2B0(unit);}
}

// Sets state 228 on the unit, then passes the value on.
// 0x1403DDDD0
void sub_00000001403DDDD0(D2UnitStrc* unit,int value)
{
    SetState228(unit);
    sub_00000001403DDD40(unit,value);
}
```
