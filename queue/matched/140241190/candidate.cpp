// Full primaryDataTbls.cpp430 GetLevelThreshold and D2ExperienceTxt.h13 real max/level record.
#include "D2Assert.h"
struct ExperienceRow {unsigned dwClass[8];unsigned dwExpRatio;};
struct ExperienceData {ExperienceRow tMax;ExperienceRow aLevels[1];};
// Actual modern eight-class expansion: nine DWORDs per record, tMax before level rows.
struct D2DataTablesStrc {char pad[0x1500];ExperienceData*pExperienceTxt;};
struct D2DataTablesSlotStrc {D2DataTablesStrc*pDataTables;void*pUnused;};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x0000000141E14C40
__forceinline D2DataTablesStrc*GetTables(unsigned char version){D2_ASSERT(version>=1&&version<=3);return g_aDataTables[version].pDataTables;}
// Source class clamp before table access; level is the actual signed32 physical index in this build.
// 0x0000000140241190
unsigned sub_0000000140241190(unsigned char version,int cls,int level){if(cls<0||cls>=8)cls=0;return GetTables(version)->pExperienceTxt->aLevels[level].dwClass[cls];}
