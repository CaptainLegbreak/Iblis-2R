
## 2r-lanes0406-esk (esk), 2026-12-16 17:29:34

Compatibility provenance: guarded original-image runner authenticates the documented original 95032 dump SHA256 88ea02724b7681cdeb79706de7f5af45e33e7306b2a8251c83086fbaba821e4c. All 105 recovered pages and residual missing-code ranges excluded. Setup pinned compiler self-test EQUAL passed before this attempt.


12 compiles; nine consecutive stalls under the tool's raw-size metric (which ranks raw435 higher than the normalized432 variant). Grounded D2MOO STATES_ToggleState wrapper and D2Common_STATES_ToggleState_6FDB8900 body with per-unit version selection and 511-state cap. Need forceinline table accessor and bit helper to model observed LTCG. Reordering old flags load before mask load reproduces all register selection and prefix until the second offset calculation. Closest normalized body: raw446 ->432 with two automatic LTCG dropped-argument setups removed; target433. At second offset computation ours forwards nState into EDX early, uses SAR EAX then CDQE/add RAX,R11; target keeps EDX for MOVSXD RDX,EAX/add RDX,R11, OR through RCX+RDX*4 then forwards nState. Everything following shifts by one byte; exactness still NOT achieved.

Tried: initial plain inline table accessor (out-of-line body), forceinline, direct wrapper versus real inline helper with early returns, explicit old/new flags, old-load/mask-load reordering (major register improvement), signed/unsigned 64-bit offset and addition commutation, pointer addition spelling, signed32 index/division (changes entry prologue), int offset combined with int state division, const global masks with mask reload (worse), C++17 (identical). Best.cpp is the automated raw-size winner; the following source is the more useful near-normalized candidate. No raw bytes or disassembly included.

```cpp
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
// LTCG inline body of D2MOO D2StatList.cpp D2Common_STATES_ToggleState_6FDB8900.
__forceinline void ToggleStateBits(D2UnitStrc* pUnit, int nState, int bSet) {
        if (pUnit->stats && pUnit->stats->flags < 0 && nState < 511) {
            const unsigned long long nIndex = (unsigned long long)nState >> 5;
            const unsigned long long nBit = (unsigned long long)nState & 31;
            StatList* pList = pUnit->stats;
            const unsigned int nOldFlags = pList->StatFlags[nIndex];
            const unsigned int nMask = g_dwBitMasks[nBit];
            unsigned int nPrevious = nMask;
            nPrevious &= nOldFlags;
            unsigned int nNewFlags;
            if (bSet) nNewFlags = nMask | nOldFlags;
            else nNewFlags = g_000000014165AC60[nBit] & nOldFlags;
            pList->StatFlags[nIndex] = nNewFlags;
            if (!nPrevious && !bSet || nPrevious && bSet) return;
            {
                const unsigned char nVersion = pUnit->tableIndex;
                const unsigned long long nOffset = (DATATBLS_GetDataTables(nVersion)->nStatesTxtRecordCount + 31) / 32;
                pList->StatFlags[nIndex + nOffset] |= nMask;
                if (Record_1401B75D0* pRecord = sub_00000001401B75D0(nVersion, nState)) {
                    if (bSet && (pRecord->dwStateFlags & 2)) pUnit->secondaryFlags |= 8;
                    else if ((pRecord->dwStateFlags & 2) && !sub_000000014029D900(pUnit, 17)) pUnit->secondaryFlags &= ~8u;
                }
            }
        }
}
// D2MOO D2States.cpp STATES_ToggleState, updated for per-unit data versions.
// 0x000000014029D1C0
void sub_000000014029D1C0(D2UnitStrc* pUnit, int nState, int bSet) {
    if (nState < 0) return;
    D2_ASSERT(pUnit && pUnit->tableIndex >= 1 && pUnit->tableIndex <= 3);
    if (nState < DATATBLS_GetDataTables(pUnit->tableIndex)->nStatesTxtRecordCount) {
        ToggleStateBits(pUnit,nState,bSet);
        sub_00000001402AA2B0(pUnit);
    }
}

```
