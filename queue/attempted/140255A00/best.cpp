#include "D2Assert.h"
struct StatList { char _unk00[0x1C]; int flags; int state; char _unk24[4]; int ownerId,ownerClass; char _unk30[0x38]; StatList* previous; char _unk70[0x60]; StatList* last; char _unkD8[0xA58]; unsigned int aFlags[1]; };
struct D2UnitStrc { char _unk00[0x88]; StatList* stats; char _unk90[0x12D]; unsigned char tableIndex; };
struct D2DataTablesStrc { char _unk00[0x2D0]; unsigned long long nStatesTxtRecordCount; };
struct D2DataTablesSlotStrc { D2DataTablesStrc* pDataTables; void* pUnused; };
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141D259C0
__forceinline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion) { D2_ASSERT(nVersion>=1 && nVersion<=3); return g_aDataTables[nVersion].pDataTables; }
__forceinline int GetStateWordCount(unsigned long long nVersion) {
    D2_ASSERT((unsigned char)(nVersion-1)<=2);
    return (int)((g_aDataTables[nVersion].pDataTables->nStatesTxtRecordCount+31)>>5);
}
// Returns whether the unit has any state selected by the supplied bit mask (D2MOO STATES_CheckStateMaskOnUnit).
// 0x0000000140255A00
int sub_0000000140255A00(D2UnitStrc* pUnit,const unsigned int* pMask) {
    if(pUnit && pUnit->stats && pUnit->stats->flags<0) {
        const unsigned int* pFlags=pUnit->stats->aFlags;
        if(pFlags) {
            const unsigned long long nVersion=pUnit->tableIndex;
            for(int i=0;i<GetStateWordCount(nVersion);++i)
                if(pFlags[i]&pMask[i]) return 1;
        }
    }
    return 0;
}

