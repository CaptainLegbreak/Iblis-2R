#include "D2Assert.h"
typedef unsigned int uint32_t;
struct StatList {
    char _unk0x00[0x1C]; int flags; int state; char _unk0x24[4]; int ownerId; int ownerClass;
    char _unk0x30[0x38]; StatList* previous; char _unk0x70[0x60]; StatList* last;
    char _unk0xD8[0xA58]; unsigned int StatFlags[1];
};
struct D2UnitStrc {
    char _unk0x00[0x88]; StatList* stats; char _unk0x90[0x98]; unsigned int secondaryFlags;
    char _unk0x12C[0x91]; unsigned char tableIndex;
};
struct D2DataTablesStrc { char _unk0x00[0x2D0]; int nStatesTxtRecordCount; };
struct D2DataTablesSlotStrc { D2DataTablesStrc* pDataTables; void* pUnused; };
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141E14C40
extern int g_dwBitMasks[]; // 0x000000014165ABB0
extern int g_000000014165AC60[]; // 0x000000014165AC60
struct Record_1401B75D0 { char aData[0x12]; unsigned char dwStateFlags; char aTail[0x31]; };
Record_1401B75D0* sub_00000001401B75D0(unsigned char nVersion, int nIndex); // 0x00000001401B75D0
int sub_000000014029D900(D2UnitStrc* pUnit, unsigned int nEntry); // 0x000000014029D900
// iblis: differs same unit layout, caller interprets result as a truth value
void sub_00000001402AA2B0(D2UnitStrc* pUnit); // 0x00000001402AA2B0
__forceinline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion) {
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}
// D2MOO D2States.cpp STATES_ToggleState with D2StatList.cpp bit-change body inlined by LTCG.
// 0x000000014029D1C0
void sub_000000014029D1C0(D2UnitStrc* pUnit, int nState, int bSet) {
    if (nState < 0) return;
    D2_ASSERT(pUnit && pUnit->tableIndex >= 1 && pUnit->tableIndex <= 3);
    if (nState < DATATBLS_GetDataTables(pUnit->tableIndex)->nStatesTxtRecordCount) {
        if (pUnit->stats && pUnit->stats->flags < 0 && nState < 511) {
            const unsigned long long nIndex = (unsigned long long)nState >> 5;
            const unsigned long long nBit = (unsigned long long)nState & 31;
            const unsigned int nMask = g_dwBitMasks[nBit];
            StatList* pList = pUnit->stats;
            const unsigned int nOldFlags = pList->StatFlags[nIndex];
            const unsigned int nPrevious = nMask & nOldFlags;
            pList->StatFlags[nIndex] = bSet ? (nMask | nOldFlags) : (g_000000014165AC60[nBit] & nOldFlags);
            if (nPrevious ? !bSet : bSet) {
                const unsigned char nVersion = pUnit->tableIndex;
                const unsigned long long nOffset = (DATATBLS_GetDataTables(nVersion)->nStatesTxtRecordCount + 31) / 32;
                pList->StatFlags[nIndex + nOffset] |= nMask;
                if (Record_1401B75D0* pRecord = sub_00000001401B75D0(nVersion, nState)) {
                    if (bSet && (pRecord->dwStateFlags & 2)) pUnit->secondaryFlags |= 8;
                    else if ((pRecord->dwStateFlags & 2) && !sub_000000014029D900(pUnit, 17)) pUnit->secondaryFlags &= ~8u;
                }
            }
        }
        sub_00000001402AA2B0(pUnit);
    }
}



