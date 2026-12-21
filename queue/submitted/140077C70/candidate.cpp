// The object behind the unit's pointer at 0x78 keeps a block whose current values it can snapshot.
struct Snapshot_140077C70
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

struct Holder_140077C70
{
    char pad000[0x448];
    Snapshot_140077C70* pSnapshot;          // 0x448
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
    Holder_140077C70* p78Holder;              // 0x078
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

void sub_000000014026C260(D2UnitStrc* unit);   // 0x000000014026C260

// Restores what 140077BB0 saved: the unit's own state and flags, its path state, and the block its holder keeps
// (not for type 5, and only when that block has a snapshot).
// 0x0000000140077C70
void sub_0000000140077C70(D2UnitStrc* pUnit)
{
    if (!pUnit->bSaved)
        return;
    pUnit->n4C = pUnit->nSaved4C;
    pUnit->n50 = pUnit->nSaved50;
    pUnit->n58 = pUnit->nSaved58;
    pUnit->nCurrentFramePrecise = pUnit->nSavedCurrentFrame;
    pUnit->nPreviousFramePrecise = pUnit->nSavedPreviousFrame;
    pUnit->nFrameCountPrecise = pUnit->nSavedFrameCount;
    pUnit->n6A = pUnit->nSaved6A;
    pUnit->dwFlagEx = (pUnit->dwFlagEx & ~0x4020u) | (pUnit->nSavedFlagEx & 0x4020);
    pUnit->secondaryFlags = (pUnit->secondaryFlags & ~0x8040000u) | (pUnit->nSavedSecondaryFlags & 0x8040000);
    sub_000000014026C260(pUnit);
    Snapshot_140077C70* pSnapshot = pUnit->p78Holder ? pUnit->p78Holder->pSnapshot : nullptr;
    if (pUnit->dwUnitType != 5 && pSnapshot && pSnapshot->bValid)
    {
        pSnapshot->aCurrent[0] = (pSnapshot->aCurrent[0] & ~1) | (pSnapshot->aSavedCurrent[0] & 1);
        pSnapshot->aCurrent[1] = pSnapshot->aSavedCurrent[1];
        pSnapshot->aCurrent[2] = pSnapshot->aSavedCurrent[2];
        pSnapshot->aCurrent[3] = pSnapshot->aSavedCurrent[3];
        pSnapshot->aExtra[0] = pSnapshot->aSavedExtra[0];
        pSnapshot->aExtra[1] = pSnapshot->aSavedExtra[1];
        pSnapshot->aExtra[2] = pSnapshot->aSavedExtra[2];
    }
}
