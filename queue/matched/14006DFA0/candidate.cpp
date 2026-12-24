// The object behind the unit's pointer at 0x78 keeps a block whose current values it can snapshot.
struct Snapshot_14006DFA0
{
    int aCurrent[4];                        // 0x00
    char pad10[0x24];
    int aExtra[3];                          // 0x34
    char pad40[0x10];
    unsigned char bValid;                   // 0x50
    char pad51[3];
    int aSavedCurrent[4];                   // 0x54
    int aSavedExtra[3];                     // 0x64
};

struct Holder_14006DFA0
{
    char pad000[0x448];
    Snapshot_14006DFA0* pSnapshot;          // 0x448
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    char pad004[0x48];
    int n4C;                                // 0x04C
    int n50;                                // 0x050
    char pad054[4];
    int n58;                                // 0x058
    int nCurrentFramePrecise;                              // 0x05C
    int nPreviousFramePrecise;                              // 0x060
    int nFrameCountPrecise;                              // 0x064
    char pad068[2];
    unsigned char n6A;                      // 0x06A
    char pad06B[0x0D];
    Holder_14006DFA0* p78Holder;              // 0x078
    char pad080[0xA4];
    unsigned int dwFlagEx;                              // 0x124
    unsigned int secondaryFlags;                              // 0x128
    char pad12C[0x60];
    unsigned char bSaved;                   // 0x18C
    char pad18D[3];
    int nSaved4C;                           // 0x190
    int nSaved50;                           // 0x194
    int nSaved58;                           // 0x198
    int nSavedCurrentFrame;                         // 0x19C
    int nSavedPreviousFrame;                         // 0x1A0
    int nSavedFrameCount;                         // 0x1A4
    unsigned char nSaved6A;                 // 0x1A8
    char pad1A9[3];
    unsigned int nSavedFlagEx;                         // 0x1AC
    unsigned int nSavedSecondaryFlags;                         // 0x1B0
};

void sub_00000001402252E0(D2UnitStrc* unit);   // 0x00000001402252E0

// Snapshots the unit's own state, its path state, and the state of the block its holder keeps (not for type 5).
// 0x000000014006DFA0
void sub_000000014006DFA0(D2UnitStrc* pUnit)
{
    pUnit->nSaved4C = pUnit->n4C;
    pUnit->nSaved50 = pUnit->n50;
    pUnit->nSaved58 = pUnit->n58;
    pUnit->nSavedCurrentFrame = pUnit->nCurrentFramePrecise;
    pUnit->nSavedPreviousFrame = pUnit->nPreviousFramePrecise;
    pUnit->nSavedFrameCount = pUnit->nFrameCountPrecise;
    pUnit->nSaved6A = pUnit->n6A;
    pUnit->nSavedFlagEx = pUnit->dwFlagEx;
    pUnit->nSavedSecondaryFlags = pUnit->secondaryFlags;
    pUnit->bSaved = 1;
    sub_00000001402252E0(pUnit);
    Snapshot_14006DFA0* pSnapshot = pUnit->p78Holder ? pUnit->p78Holder->pSnapshot : nullptr;
    if (pUnit->dwUnitType != 5 && pSnapshot)
    {
        pSnapshot->aSavedCurrent[0] = pSnapshot->aCurrent[0];
        pSnapshot->aSavedCurrent[1] = pSnapshot->aCurrent[1];
        pSnapshot->aSavedCurrent[2] = pSnapshot->aCurrent[2];
        pSnapshot->aSavedCurrent[3] = pSnapshot->aCurrent[3];
        pSnapshot->aSavedExtra[0] = pSnapshot->aExtra[0];
        pSnapshot->aSavedExtra[1] = pSnapshot->aExtra[1];
        pSnapshot->aSavedExtra[2] = pSnapshot->aExtra[2];
        pSnapshot->bValid = 1;
    }
}
